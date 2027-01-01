#include <algorithm>
#include <array>
#include <cstddef>
#include <cstdint>
#include <memory>
#include <ranges>
#include <type_traits>
#include <vector>

#if defined(__clang__) && (defined(__x86_64__) || defined(_M_X64))
#include <immintrin.h>
#ifdef _MSC_VER
#include <intrin.h>
#else
#include <cpuid.h>
#endif
#endif

namespace {

constexpr int kSseLanes = 8;
constexpr int kAvx2Lanes = 16;
constexpr std::size_t kCapacityAlignment = static_cast<std::size_t>(kAvx2Lanes);
constexpr std::size_t kSmallCapacity = static_cast<std::size_t>(kSseLanes);

constexpr auto padded_capacity(std::size_t real_capacity) -> std::size_t {
    if (real_capacity <= kSmallCapacity) {
        return kSmallCapacity;
    }

    return (real_capacity + (kCapacityAlignment - 1)) & ~(kCapacityAlignment - 1);
}

#if defined(__clang__) && (defined(__x86_64__) || defined(_M_X64))
namespace {

// NOLINTBEGIN(cppcoreguidelines-avoid-magic-numbers,readability-magic-numbers): CPUID leaf indices and feature bits from the Intel SDM
constexpr unsigned int kCpuidFeaturesLeaf = 1U;
constexpr unsigned int kCpuidExtendedFeaturesLeaf = 7U;
constexpr unsigned int kOsxsaveBitIndex = 27U;
constexpr unsigned int kAvxBitIndex = 28U;
constexpr unsigned int kAvx2BitIndex = 5U;
constexpr unsigned int kXcr0YmmMask = 6U;
constexpr std::size_t kCpuidRegisterCount = 4U;
// NOLINTEND(cppcoreguidelines-avoid-magic-numbers,readability-magic-numbers)

constexpr unsigned int kOsxsaveMask = 1U << kOsxsaveBitIndex;
constexpr unsigned int kAvxMask = 1U << kAvxBitIndex;
constexpr unsigned int kAvx2Mask = 1U << kAvx2BitIndex;
constexpr unsigned int kRequiredFeatureMask = kOsxsaveMask | kAvxMask;

struct CpuidRegisters {
    unsigned int eax;
    unsigned int ebx;
    unsigned int ecx;
    unsigned int edx;
};

auto read_cpuid(unsigned int leaf, unsigned int subleaf) -> CpuidRegisters {
#ifdef _MSC_VER
    std::array<int, kCpuidRegisterCount> registers{};
    __cpuidex(registers.data(), static_cast<int>(leaf), static_cast<int>(subleaf));
    return CpuidRegisters{
        .eax = static_cast<unsigned int>(registers[0]),
        .ebx = static_cast<unsigned int>(registers[1]),
        .ecx = static_cast<unsigned int>(registers[2]),
        .edx = static_cast<unsigned int>(registers[3]),
    };
#else
    CpuidRegisters registers{};
    __cpuid_count(leaf, subleaf, registers.eax, registers.ebx, registers.ecx, registers.edx);
    return registers;
#endif
}

auto read_xcr0_low() -> unsigned int {
#ifdef _MSC_VER
    return static_cast<unsigned int>(_xgetbv(0));
#else
    unsigned int low = 0;
    unsigned int high = 0;
    __asm__ volatile("xgetbv" : "=a"(low), "=d"(high) : "c"(0));
    return low;
#endif
}

auto detect_avx2() -> bool {
    const CpuidRegisters features = read_cpuid(kCpuidFeaturesLeaf, 0U);
    if ((features.ecx & kRequiredFeatureMask) != kRequiredFeatureMask) {
        return false;
    }

    if ((read_xcr0_low() & kXcr0YmmMask) != kXcr0YmmMask) {
        return false;
    }

    const CpuidRegisters extended = read_cpuid(kCpuidExtendedFeaturesLeaf, 0U);
    return (extended.ebx & kAvx2Mask) != 0U;
}

auto has_avx2() -> bool {
    static const bool supported = detect_avx2();
    return supported;
}

template <int Width>
constexpr auto make_lane_table() -> std::array<std::int16_t, Width> {
    std::array<std::int16_t, Width> lanes{};
    int index = 0;
    for (auto& lane : lanes) {
        lane = static_cast<std::int16_t>(index);
        ++index;
    }

    return lanes;
}

template <int Width>
struct LaneOps {
    using Vector = std::conditional_t<Width == kAvx2Lanes, __m256i, __m128i>;

    __attribute__((target("avx2"), always_inline)) static auto load(const std::uint16_t* pointer) -> Vector {
        if constexpr (Width == kAvx2Lanes) {
            return _mm256_loadu_si256(reinterpret_cast<const __m256i*>(pointer));
        } else {
            return _mm_loadu_si128(reinterpret_cast<const __m128i*>(pointer));
        }
    }

    __attribute__((target("avx2"), always_inline)) static auto store(std::uint16_t* pointer, Vector value) -> void {
        if constexpr (Width == kAvx2Lanes) {
            _mm256_storeu_si256(reinterpret_cast<__m256i*>(pointer), value);
        } else {
            _mm_storeu_si128(reinterpret_cast<__m128i*>(pointer), value);
        }
    }

    __attribute__((target("avx2"), always_inline)) static auto add(Vector left, Vector right) -> Vector {
        if constexpr (Width == kAvx2Lanes) {
            return _mm256_add_epi16(left, right);
        } else {
            return _mm_add_epi16(left, right);
        }
    }

    __attribute__((target("avx2"), always_inline)) static auto max(Vector left, Vector right) -> Vector {
        if constexpr (Width == kAvx2Lanes) {
            return _mm256_max_epu16(left, right);
        } else {
            return _mm_max_epu16(left, right);
        }
    }

    __attribute__((target("avx2"), always_inline)) static auto broadcast(const std::uint16_t value) -> Vector {
        if constexpr (Width == kAvx2Lanes) {
            return _mm256_set1_epi16(static_cast<short>(value));
        } else {
            return _mm_set1_epi16(static_cast<short>(value));
        }
    }

    __attribute__((target("avx2"), always_inline)) static auto multiply_low(Vector left, Vector right) -> Vector {
        if constexpr (Width == kAvx2Lanes) {
            return _mm256_mullo_epi16(left, right);
        } else {
            return _mm_mullo_epi16(left, right);
        }
    }

    __attribute__((target("avx2"), always_inline)) static auto lane_indices() -> Vector {
        static constexpr auto lane_table = make_lane_table<Width>();
        if constexpr (Width == kAvx2Lanes) {
            return _mm256_loadu_si256(reinterpret_cast<const __m256i*>(lane_table.data()));
        } else {
            return _mm_loadu_si128(reinterpret_cast<const __m128i*>(lane_table.data()));
        }
    }
};

}  // namespace
#endif

class BoxRemover {
    static constexpr int kDirectColorLimit = 1024;

    struct Workspace {
        const int* weights;
        const int* previous_same;
        const int* chain_positions;
        const std::uint16_t* chain_tails;
        const std::size_t* capacity;
        const std::size_t* chain_bases;
        const std::size_t* chain_strides;
        const std::size_t* offset;
        std::uint16_t* memo;
    };

public:
    explicit BoxRemover(const std::vector<int>& boxes) {
        compress_runs(boxes);
        build_links_and_layout();
    }

    auto max_points() -> int {
        const int run_count = static_cast<int>(colors_.size());
        if (run_count == 0) {
            return 0;
        }

        const Workspace workspace{
            .weights = weights_.data(),
            .previous_same = previous_same_.data(),
            .chain_positions = chain_positions_.data(),
            .chain_tails = chain_tails_.data(),
            .capacity = capacity_.data(),
            .chain_bases = chain_bases_.data(),
            .chain_strides = chain_strides_.data(),
            .offset = offset_.data(),
            .memo = memo_.get(),
        };

        for (int right = 0; right < run_count; ++right) {
            compute_right(workspace, right);
        }

        return static_cast<int>(workspace.memo[workspace.offset[static_cast<std::size_t>(run_count - 1)]]);
    }

private:
    auto compute_right(const Workspace& workspace, int right) -> void {
        const auto right_index = static_cast<std::size_t>(right);
        std::uint16_t* const row = workspace.memo + workspace.offset[right_index];

        const std::uint16_t* previous_row = row;
        std::size_t previous_stride = workspace.capacity[right_index];
        if (right > 0) {
            const auto previous_index = static_cast<std::size_t>(right - 1);
            previous_row = workspace.memo + workspace.offset[previous_index];
            previous_stride = workspace.capacity[previous_index];
        }

        const int valid_entries = build_chain(workspace, right, previous_row, previous_stride);
#if defined(__clang__) && (defined(__x86_64__) || defined(_M_X64))
        if (has_avx2()) {
            fill_right_avx2(workspace, right, valid_entries);
        } else {
            fill_right_scalar(workspace, right, valid_entries);
        }
#else
        fill_right_scalar(workspace, right, valid_entries);
#endif
    }

    auto build_chain(const Workspace& workspace, int right, const std::uint16_t* previous_row,
                     std::size_t previous_stride) -> int {
        int length = 0;
        for (int split = workspace.previous_same[static_cast<std::size_t>(right)]; split >= 0;
             split = workspace.previous_same[static_cast<std::size_t>(split)]) {
            const auto split_index = static_cast<std::size_t>(split);
            const auto entry_index = static_cast<std::size_t>(length);
            chain_positions_[entry_index] = split;
            chain_bases_[entry_index] = workspace.offset[split_index];
            chain_strides_[entry_index] = workspace.capacity[split_index];
            chain_tails_[entry_index] = previous_row[(split_index + 1) * previous_stride];
            ++length;
        }

        return length;
    }

    // NOLINTNEXTLINE(bugprone-easily-swappable-parameters): private helper called from a single site with positional arguments
    static auto fill_right_scalar(const Workspace& workspace, int right, int valid_entries) -> void {
        const auto right_index = static_cast<std::size_t>(right);
        const int stride = static_cast<int>(workspace.capacity[right_index]);
        const int right_weight = workspace.weights[right_index];
        std::uint16_t* const row = workspace.memo + workspace.offset[right_index];

        const std::uint16_t* previous_row = row;
        auto previous_stride = static_cast<std::size_t>(stride);
        if (right > 0) {
            const auto previous_index = static_cast<std::size_t>(right - 1);
            previous_row = workspace.memo + workspace.offset[previous_index];
            previous_stride = workspace.capacity[previous_index];
        }

        const std::uint16_t* const memo = workspace.memo;
        const int* const positions = workspace.chain_positions;
        const std::size_t* const bases = workspace.chain_bases;
        const std::size_t* const strides = workspace.chain_strides;
        const std::uint16_t* const tails = workspace.chain_tails;
        for (int left = 0; left <= right; ++left) {
            const auto left_index = static_cast<std::size_t>(left);
            while (valid_entries > 0 && positions[static_cast<std::size_t>(valid_entries - 1)] < left) {
                --valid_entries;
            }

            const int without_right =
                (left < right) ? static_cast<int>(previous_row[left_index * previous_stride]) : 0;
            const auto base_points = static_cast<std::uint16_t>(without_right);
            std::uint16_t* const state = row + (left_index * static_cast<std::size_t>(stride));
            for (int extra = 0; extra < stride; ++extra) {
                const auto merged = static_cast<std::uint16_t>(extra + right_weight);
                state[extra] = static_cast<std::uint16_t>((merged * merged) + base_points);
            }

            for (int entry = 0; entry < valid_entries; ++entry) {
                const auto entry_index = static_cast<std::size_t>(entry);
                const std::size_t base =
                    bases[entry_index] + (left_index * strides[entry_index]) + static_cast<std::size_t>(right_weight);
                const std::uint16_t* __restrict source = memo + base;
                const std::uint16_t tail = tails[entry_index];
                for (int extra = 0; extra < stride; ++extra) {
                    const auto candidate = static_cast<std::uint16_t>(source[extra] + tail);
                    const std::uint16_t current = state[extra];
                    state[extra] = (candidate > current) ? candidate : current;
                }
            }
        }
    }

#if defined(__clang__) && (defined(__x86_64__) || defined(_M_X64))
    template <int Width>
    __attribute__((target("avx2"), always_inline))
    // NOLINTNEXTLINE(bugprone-easily-swappable-parameters,readability-function-cognitive-complexity): single SIMD kernel keeps row/chunk/entry loops together for vector register allocation; positional arguments come from one call site
    static auto fill_right_fixed(const Workspace& workspace, int right, int valid_entries) -> void {
        using Ops = LaneOps<Width>;
        using Vector = Ops::Vector;
        const auto right_index = static_cast<std::size_t>(right);
        const int stride = static_cast<int>(workspace.capacity[right_index]);
        const int right_weight = workspace.weights[right_index];
        std::uint16_t* const row = workspace.memo + workspace.offset[right_index];

        const std::uint16_t* previous_row = row;
        auto previous_stride = static_cast<std::size_t>(stride);
        if (right > 0) {
            const auto previous_index = static_cast<std::size_t>(right - 1);
            previous_row = workspace.memo + workspace.offset[previous_index];
            previous_stride = workspace.capacity[previous_index];
        }

        const std::uint16_t* const memo = workspace.memo;
        const int* const positions = workspace.chain_positions;
        const std::size_t* const bases = workspace.chain_bases;
        const std::size_t* const strides = workspace.chain_strides;
        const std::uint16_t* const tails = workspace.chain_tails;
        using RowPointer = const std::uint16_t*;

        const int chunks = stride / Width;
        const Vector lanes = Ops::lane_indices();
        int active = valid_entries;
        int left = 0;
        for (; left + 3 < right; left += 4) {
            while (active > 0 && positions[static_cast<std::size_t>(active - 1)] < left) {
                --active;
            }

            int valid1 = active;
            while (valid1 > 0 && positions[static_cast<std::size_t>(valid1 - 1)] < left + 1) {
                --valid1;
            }

            int valid2 = valid1;
            while (valid2 > 0 && positions[static_cast<std::size_t>(valid2 - 1)] < left + 2) {
                --valid2;
            }

            int valid3 = valid2;
            while (valid3 > 0 && positions[static_cast<std::size_t>(valid3 - 1)] < left + 3) {
                --valid3;
            }

            const Vector base0 =
                Ops::broadcast(previous_row[static_cast<std::size_t>(left) * previous_stride]);
            const Vector base1 =
                Ops::broadcast(previous_row[static_cast<std::size_t>(left + 1) * previous_stride]);
            const Vector base2 =
                Ops::broadcast(previous_row[static_cast<std::size_t>(left + 2) * previous_stride]);
            const Vector base3 =
                Ops::broadcast(previous_row[static_cast<std::size_t>(left + 3) * previous_stride]);
            const auto first_state = static_cast<std::size_t>(left) * static_cast<std::size_t>(stride);
            const auto stride_step = static_cast<std::size_t>(stride);
            std::uint16_t* const state0 = row + first_state;
            std::uint16_t* const state1 = state0 + stride_step;
            std::uint16_t* const state2 = state1 + stride_step;
            std::uint16_t* const state3 = state2 + stride_step;

            for (int chunk = 0; chunk < chunks; ++chunk) {
                const int chunk_offset = chunk * Width;
                const Vector offset_lanes =
                    Ops::broadcast(static_cast<std::uint16_t>(chunk_offset + right_weight));
                const Vector merged = Ops::add(lanes, offset_lanes);
                const Vector square = Ops::multiply_low(merged, merged);
                Vector best0 = Ops::add(square, base0);
                Vector best1 = Ops::add(square, base1);
                Vector best2 = Ops::add(square, base2);
                Vector best3 = Ops::add(square, base3);
#pragma clang loop unroll_count(2)
                for (int entry = 0; entry < valid3; ++entry) {
                    const auto entry_index = static_cast<std::size_t>(entry);
                    const std::size_t step = strides[entry_index];
                    const RowPointer base_pointer = memo + bases[entry_index] +
                                                    (static_cast<std::size_t>(left) * step) +
                                                    static_cast<std::size_t>(right_weight + chunk_offset);
                    const Vector tail = Ops::broadcast(tails[entry_index]);
                    best0 = Ops::max(best0, Ops::add(Ops::load(base_pointer), tail));
                    best1 = Ops::max(best1, Ops::add(Ops::load(base_pointer + step), tail));
                    best2 = Ops::max(best2, Ops::add(Ops::load(base_pointer + (2 * step)), tail));
                    best3 = Ops::max(best3, Ops::add(Ops::load(base_pointer + (3 * step)), tail));
                }

                for (int entry = valid3; entry < active; ++entry) {
                    const auto entry_index = static_cast<std::size_t>(entry);
                    const std::size_t step = strides[entry_index];
                    const RowPointer base_pointer = memo + bases[entry_index] +
                                                    (static_cast<std::size_t>(left) * step) +
                                                    static_cast<std::size_t>(right_weight + chunk_offset);
                    const Vector tail = Ops::broadcast(tails[entry_index]);
                    best0 = Ops::max(best0, Ops::add(Ops::load(base_pointer), tail));
                }

                for (int entry = valid3; entry < valid1; ++entry) {
                    const auto entry_index = static_cast<std::size_t>(entry);
                    const std::size_t step = strides[entry_index];
                    const RowPointer base_pointer = memo + bases[entry_index] +
                                                    (static_cast<std::size_t>(left) * step) +
                                                    static_cast<std::size_t>(right_weight + chunk_offset);
                    const Vector tail = Ops::broadcast(tails[entry_index]);
                    best1 = Ops::max(best1, Ops::add(Ops::load(base_pointer + step), tail));
                }

                for (int entry = valid3; entry < valid2; ++entry) {
                    const auto entry_index = static_cast<std::size_t>(entry);
                    const std::size_t step = strides[entry_index];
                    const RowPointer base_pointer = memo + bases[entry_index] +
                                                    (static_cast<std::size_t>(left) * step) +
                                                    static_cast<std::size_t>(right_weight + chunk_offset);
                    const Vector tail = Ops::broadcast(tails[entry_index]);
                    best2 = Ops::max(best2, Ops::add(Ops::load(base_pointer + (2 * step)), tail));
                }

                Ops::store(state0 + chunk_offset, best0);
                Ops::store(state1 + chunk_offset, best1);
                Ops::store(state2 + chunk_offset, best2);
                Ops::store(state3 + chunk_offset, best3);
            }

            active = valid3;
        }

        for (; left <= right; ++left) {
            while (active > 0 && positions[static_cast<std::size_t>(active - 1)] < left) {
                --active;
            }

            const std::uint16_t without_right =
                (left < right) ? previous_row[static_cast<std::size_t>(left) * previous_stride] : 0;
            const Vector base_points = Ops::broadcast(without_right);
            std::uint16_t* const state = row + (static_cast<std::size_t>(left) * static_cast<std::size_t>(stride));
            for (int chunk = 0; chunk < chunks; ++chunk) {
                const int chunk_offset = chunk * Width;
                const Vector offset_lanes =
                    Ops::broadcast(static_cast<std::uint16_t>(chunk_offset + right_weight));
                const Vector merged = Ops::add(lanes, offset_lanes);
                Vector best = Ops::add(Ops::multiply_low(merged, merged), base_points);
                for (int entry = 0; entry < active; ++entry) {
                    const auto entry_index = static_cast<std::size_t>(entry);
                    const std::size_t step = strides[entry_index];
                    const RowPointer source_pointer = memo + bases[entry_index] +
                                                       (static_cast<std::size_t>(left) * step) +
                                                       static_cast<std::size_t>(right_weight + chunk_offset);
                    const Vector source = Ops::load(source_pointer);
                    const Vector tail = Ops::broadcast(tails[entry_index]);
                    best = Ops::max(best, Ops::add(source, tail));
                }

                Ops::store(state + chunk_offset, best);
            }
        }
    }

    __attribute__((target("avx2")))
    static auto fill_right_avx2(const Workspace& workspace, int right, int valid_entries) -> void {
        if (workspace.capacity[static_cast<std::size_t>(right)] == kSmallCapacity) {
            fill_right_fixed<kSseLanes>(workspace, right, valid_entries);
        } else {
            fill_right_fixed<kAvx2Lanes>(workspace, right, valid_entries);
        }
    }
#endif

    auto compress_runs(const std::vector<int>& boxes) -> void {
        colors_.reserve(boxes.size());
        weights_.reserve(boxes.size());
        for (const int box : boxes) {
            if (!colors_.empty() && colors_.back() == box) {
                ++weights_.back();
                continue;
            }

            colors_.push_back(box);
            weights_.push_back(1);
        }
    }

    auto build_links_and_layout() -> void {
        const std::size_t run_count = colors_.size();
        previous_same_.assign(run_count, -1);
        if (run_count == 0) {
            return;
        }

        capacity_.assign(run_count, 0);
        bool direct_colors = true;
        int max_color = 0;
        for (const int color : colors_) {
            if (color <= 0) {
                direct_colors = false;
                break;
            }

            max_color = std::max(max_color, color);
        }

        if (direct_colors && max_color <= kDirectColorLimit) {
            const auto color_slots = static_cast<std::size_t>(max_color) + 1;
            std::vector<int> last_position(color_slots, -1);
            for (std::size_t index = 0; index < run_count; ++index) {
                const auto slot = static_cast<std::size_t>(colors_[index]);
                previous_same_[index] = last_position[slot];
                last_position[slot] = static_cast<int>(index);
            }

            std::vector<int> suffix_weight(color_slots, 0);
            for (std::size_t reverse = run_count; reverse > 0; --reverse) {
                const std::size_t index = reverse - 1;
                const auto slot = static_cast<std::size_t>(colors_[index]);
                const std::size_t real_capacity = static_cast<std::size_t>(suffix_weight[slot]) + 1;
                capacity_[index] = padded_capacity(real_capacity);
                suffix_weight[slot] += weights_[index];
            }
        } else {
            std::vector<int> distinct(colors_);
            std::ranges::sort(distinct);
            const auto unique_end = std::ranges::unique(distinct);
            distinct.erase(unique_end.begin(), unique_end.end());

            std::vector<std::size_t> slots(run_count, 0);
            for (std::size_t index = 0; index < run_count; ++index) {
                const auto position = std::ranges::lower_bound(distinct, colors_[index]);
                slots[index] = static_cast<std::size_t>(position - distinct.begin());
            }

            std::vector<int> last_position(distinct.size(), -1);
            for (std::size_t index = 0; index < run_count; ++index) {
                const std::size_t slot = slots[index];
                previous_same_[index] = last_position[slot];
                last_position[slot] = static_cast<int>(index);
            }

            std::vector<int> suffix_weight(distinct.size(), 0);
            for (std::size_t reverse = run_count; reverse > 0; --reverse) {
                const std::size_t index = reverse - 1;
                const std::size_t slot = slots[index];
                const std::size_t real_capacity = static_cast<std::size_t>(suffix_weight[slot]) + 1;
                capacity_[index] = padded_capacity(real_capacity);
                suffix_weight[slot] += weights_[index];
            }
        }

        offset_.assign(run_count, 0);
        std::size_t total_states = 0;
        for (std::size_t index = 0; index < run_count; ++index) {
            offset_[index] = total_states;
            total_states += (index + 1) * capacity_[index];
        }

        memo_ = std::make_unique_for_overwrite<std::uint16_t[]>(total_states);  // NOLINT(cppcoreguidelines-avoid-c-arrays,modernize-avoid-c-arrays): unbounded array form allocates the runtime-sized buffer without zero-initialization
        chain_positions_.resize(run_count);
        chain_bases_.resize(run_count);
        chain_strides_.resize(run_count);
        chain_tails_.resize(run_count);
    }

    std::vector<int> colors_;
    std::vector<int> weights_;
    std::vector<int> previous_same_;
    std::vector<int> chain_positions_;
    std::vector<std::uint16_t> chain_tails_;
    std::vector<std::size_t> capacity_;
    std::vector<std::size_t> chain_bases_;
    std::vector<std::size_t> chain_strides_;
    std::vector<std::size_t> offset_;
    // NOLINTNEXTLINE(cppcoreguidelines-avoid-c-arrays,modernize-avoid-c-arrays): unbounded array ownership matches make_unique_for_overwrite<std::uint16_t[]>
    std::unique_ptr<std::uint16_t[]> memo_;
};

}  // namespace

class Solution {
public:
    auto removeBoxes(std::vector<int>& boxes) -> int {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        BoxRemover remover(boxes);

        return remover.max_points();
    }
};
