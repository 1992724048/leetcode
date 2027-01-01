#include <algorithm>
#include <bit>
#include <cstddef>
#include <cstdint>
#include <cmath>
#include <cstring>
#include <string>
#include <vector>

#if defined(__SSE2__) || defined(_M_X64) || (defined(_M_IX86_FP) && _M_IX86_FP >= 2)
#define STICKERS_HAS_SSE2 1  // NOLINT(cppcoreguidelines-macro-usage): feature test macro selects the SSE2 code path in preprocessor conditionals
#include <emmintrin.h>
#else
#define STICKERS_HAS_SSE2 0  // NOLINT(cppcoreguidelines-macro-usage): feature test macro selects the SSE2 code path in preprocessor conditionals
#endif

namespace {

constexpr int max_letters = 15;
constexpr int max_stickers = 50;
constexpr int max_state_count = static_cast<int>(1U << static_cast<unsigned int>(max_letters));
constexpr int max_bound_sets = 4;
constexpr int max_weighted_sets = max_bound_sets;
constexpr int max_value = 15;
constexpr int byte_lanes = 16;
constexpr int half_lanes = byte_lanes / 2;
constexpr unsigned int byte_bits = 8;
constexpr int alphabet_size = 26;
constexpr std::size_t popcount_table_size = 256;
constexpr std::uint32_t byte_mask = 0xFFU;
constexpr std::uint64_t guard_bits = 0x8080808080808080ULL;
constexpr int hash_table_size = 256;
constexpr int dedupe_table_size = 128;
constexpr std::uint32_t hash_multiplier = 2654435761U;
constexpr std::uint64_t hash_multiplier64 = 2654435761ULL;
constexpr std::uint32_t hash_shift8 = 24U;
constexpr std::uint32_t hash_shift7 = 25U;
constexpr std::uint32_t hash_mask8 = 255U;
constexpr std::uint32_t hash_mask7 = 127U;
constexpr unsigned int profile_hash_shift = 57U;
constexpr std::uint16_t empty_slot = 0xFFFFU;
constexpr int subset_refine_trigger = 600;
constexpr int weighted_refine_trigger = 1500;
constexpr int cover_accum_capacity = 64;
constexpr int ratio_scale = 256;
constexpr double water_fill_huge = 1e100;
constexpr double water_fill_epsilon = 1e-12;
constexpr double water_fill_delta_limit = 1e90;
constexpr double water_fill_slack_epsilon = 1e-9;
constexpr double weight_scale = 4096.0;

template <typename Index>
constexpr auto index_of(const Index value) -> std::size_t {
    return static_cast<std::size_t>(value);
}

template <typename Value, std::size_t Capacity>
struct FixedArray {
    Value values[Capacity];  // NOLINT(cppcoreguidelines-avoid-c-arrays,modernize-avoid-c-arrays): fixed-capacity stack storage; callers pass only validated slot indices

    constexpr auto operator[](const std::size_t index) -> Value& {
        return values[index];  // NOLINT(cppcoreguidelines-pro-bounds-constant-array-index,clang-analyzer-security.ArrayBound): callers pass bounded state indices; checked access would add branches to hot loops
    }

    constexpr auto operator[](const std::size_t index) const -> const Value& {
        return values[index];  // NOLINT(cppcoreguidelines-pro-bounds-constant-array-index,clang-analyzer-security.ArrayBound): callers pass bounded state indices; checked access would add branches to hot loops
    }

    [[nodiscard]] constexpr auto begin() -> Value* {
        return values;
    }

    [[nodiscard]] constexpr auto data() -> Value* {
        return values;
    }

    [[nodiscard]] constexpr auto data() const -> const Value* {
        return values;
    }

    constexpr auto fill(const Value& value) -> void {
        std::fill_n(values, Capacity, value);
    }
};

constexpr auto make_popcount_table() -> FixedArray<std::uint8_t, popcount_table_size> {
    FixedArray<std::uint8_t, popcount_table_size> table{};
    for (std::size_t value = 1; value < popcount_table_size; ++value) {
        table[value] = static_cast<std::uint8_t>(table[value >> 1U] + static_cast<std::uint8_t>(value & 1U));
    }
    return table;
}

inline constexpr auto popcount_table = make_popcount_table();

[[nodiscard]] constexpr auto popcount16(const std::uint32_t value) -> int {
    return static_cast<int>(popcount_table[index_of(value & byte_mask)]) + static_cast<int>(popcount_table[index_of((value >> byte_bits) & byte_mask)]);
}

[[nodiscard]] constexpr auto masked_popcount(const std::uint16_t left, const std::uint16_t right) -> int {
    return popcount16(static_cast<std::uint32_t>(left) & static_cast<std::uint32_t>(right));
}

constexpr auto make_ceil_table() -> FixedArray<FixedArray<std::uint8_t, byte_lanes>, byte_lanes> {
    FixedArray<FixedArray<std::uint8_t, byte_lanes>, byte_lanes> table{};
    for (int value = 0; value <= max_value; ++value) {
        for (int divisor = 1; divisor <= max_value; ++divisor) {
            table[index_of(value)][index_of(divisor)] = static_cast<std::uint8_t>((value + divisor - 1) / divisor);
        }
    }
    return table;
}

inline constexpr auto ceil_table = make_ceil_table();

[[nodiscard]] constexpr auto bytes_at_most(const std::uint64_t left, const std::uint64_t right) -> bool {
    return ((((right | guard_bits) - left) & guard_bits) == guard_bits);
}

[[nodiscard]] constexpr auto letter_index(const char letter_char) -> int {
    return static_cast<unsigned char>(letter_char) - static_cast<unsigned char>('a');
}

#if STICKERS_HAS_SSE2

auto load_vector(const void* source, __m128i& target) -> void {
    target = _mm_loadu_si128(static_cast<const __m128i*>(source));
}

auto store_vector(const __m128i& source, void* target) -> void {
    _mm_storeu_si128(static_cast<__m128i*>(target), source);
}

#endif

#if STICKERS_HAS_SSE2
constexpr int block_bytes = 16;
constexpr int small_memo_limit = 512;
constexpr int slot_bulk_int = (alphabet_size / 4) * 4;
constexpr int slot_bulk_short = (alphabet_size / 8) * 8;

auto compiler_barrier(const void* pointer) -> void {
#if defined(__clang__) || defined(__GNUC__)
    asm volatile("" : : "r"(pointer) : "memory");
#else
    static_cast<void>(pointer);
#endif
}

template <std::size_t Size>
auto fill_block(void* target, const __m128i value) -> void {
    auto* bytes = static_cast<unsigned char*>(target);
    for (std::size_t offset = 0; offset < Size; offset += block_bytes) {
        _mm_storeu_si128(reinterpret_cast<__m128i*>(bytes + offset), value);
        compiler_barrier(bytes + offset);
    }
}

template <std::size_t Size>
auto zero_block(void* target) -> void {
    fill_block<Size>(target, _mm_setzero_si128());
}
#else
template <std::size_t Size>
auto zero_block(void* target) -> void {
    std::memset(target, 0, Size);
}
#endif

auto clear_memo(std::uint8_t* memo, const int count) -> void {
#if STICKERS_HAS_SSE2
    if (count <= small_memo_limit) {
        const __m128i zero = _mm_setzero_si128();
        for (int offset = 0; offset < count; offset += block_bytes) {
            _mm_storeu_si128(reinterpret_cast<__m128i*>(memo + offset), zero);
            compiler_barrier(memo + offset);
        }
        return;
    }
#endif
    std::fill_n(memo, count, std::uint8_t{0});
}
struct TargetShape {
    FixedArray<int, alphabet_size> slot_of;
    FixedArray<std::uint16_t, alphabet_size> letter_bits;
    FixedArray<std::uint8_t, max_letters> caps;
    int distinct = 0;
    int target_length = 0;
};

auto analyze_target(const std::string& target, TargetShape& shape) -> void {
#if STICKERS_HAS_SSE2
    fill_block<slot_bulk_int * sizeof(int)>(shape.slot_of.data(), _mm_set1_epi32(-1));
    shape.slot_of[index_of(slot_bulk_int)] = -1;
    shape.slot_of[index_of(slot_bulk_int + 1)] = -1;
    zero_block<slot_bulk_short * sizeof(std::uint16_t)>(shape.letter_bits.data());
    shape.letter_bits[index_of(slot_bulk_short)] = 0;
    shape.letter_bits[index_of(slot_bulk_short + 1)] = 0;
#else
    shape.slot_of.fill(-1);
    shape.letter_bits.fill(0);
#endif
    for (const char letter_char : target) {
        ++shape.target_length;
        const int letter = letter_index(letter_char);
        const int slot = shape.slot_of[index_of(letter)];
        if (slot < 0) {
            shape.slot_of[index_of(letter)] = shape.distinct;
            shape.letter_bits[index_of(letter)] = static_cast<std::uint16_t>(1U << static_cast<unsigned int>(shape.distinct));
            shape.caps[index_of(shape.distinct)] = 1;
            ++shape.distinct;
        } else {
            ++shape.caps[index_of(slot)];
        }
    }
}

// Solver for targets whose letters are all distinct: states are bitmasks of remaining letters.
struct DistinctSolver {
    int letter_count = 0;
    int kept_count = 0;
    int bound_set_count = 0;
    int transition_counter = 0;
    int upper_bound = 0;
    int bounds_version = 0;
    int weighted_slot_count = 0;
    int max_sticker = 0;
    bool refined_subsets = false;
    bool refined_weighted = false;
    FixedArray<std::uint16_t, max_stickers> kept_masks;
    FixedArray<int, max_letters> candidate_count;
    FixedArray<int, max_letters> letter_order;
    FixedArray<FixedArray<std::uint16_t, max_stickers>, max_letters> candidates;
    FixedArray<FixedArray<std::uint8_t, max_stickers>, max_letters> candidate_ids;
    FixedArray<std::uint16_t, hash_table_size> mask_table;
    FixedArray<std::uint16_t, max_bound_sets> bound_masks;
    FixedArray<int, max_bound_sets> bound_covers;
    FixedArray<std::uint8_t, max_bound_sets> bound_kind;
    FixedArray<std::uint8_t, max_bound_sets> bound_slot;
    FixedArray<int, max_bound_sets> bound_denoms;
    FixedArray<FixedArray<std::uint8_t, byte_lanes>, max_bound_sets> bound_value;
    FixedArray<FixedArray<int, hash_table_size>, max_weighted_sets> weight_low_tables;
    FixedArray<FixedArray<int, dedupe_table_size>, max_weighted_sets> weight_high_tables;
    FixedArray<FixedArray<int, max_letters>, max_weighted_sets> weighted_values;
    FixedArray<std::uint8_t, max_state_count> memo;

    // NOLINTNEXTLINE(bugprone-easily-swappable-parameters): bounds lookup takes a state mask and a pruning limit from a single call site
    [[nodiscard]] auto reaches_bound(const std::uint16_t need, const int threshold) const -> bool {
        for (int set_index = 0; set_index < bound_set_count; ++set_index) {
            if (bound_kind[index_of(set_index)] == 0) {
                const int count = masked_popcount(need, bound_masks[index_of(set_index)]);
                const int bound_hit = bound_value[index_of(set_index)][index_of(count)];
                if (bound_hit >= threshold) {
                    return true;
                }
            } else {
                const int slot = bound_slot[index_of(set_index)];
                const int dot = weight_low_tables[index_of(slot)][need & 0xFFU] + weight_high_tables[index_of(slot)][need >> 8U];
                if (dot > (threshold - 1) * bound_denoms[index_of(set_index)]) {
                    return true;
                }
            }
        }
        return false;
    }

    [[nodiscard]] auto full_bound(const std::uint16_t need) const -> int {
        int result = 0;
        for (int set_index = 0; set_index < bound_set_count; ++set_index) {
            int candidate = 0;
            if (bound_kind[index_of(set_index)] == 0) {
                const int count = masked_popcount(need, bound_masks[index_of(set_index)]);
                candidate = static_cast<int>(bound_value[index_of(set_index)][index_of(count)]);
            } else {
                const int slot = bound_slot[index_of(set_index)];
                const int dot = weight_low_tables[index_of(slot)][need & 0xFFU] + weight_high_tables[index_of(slot)][need >> 8U];
                const int denom = bound_denoms[index_of(set_index)];
                candidate = (dot + denom - 1) / denom;
            }
            result = std::max(result, candidate);
        }
        return result;
    }

    [[nodiscard]] static constexpr auto has_letter(const std::uint16_t mask, const int letter) -> bool {
        return (static_cast<std::uint32_t>(mask) & (1U << static_cast<unsigned int>(letter))) != 0U;
    }

    [[nodiscard]] static constexpr auto remove_letters(const std::uint16_t mask, const std::uint16_t covered) -> std::uint16_t {
        return static_cast<std::uint16_t>(static_cast<std::uint32_t>(mask) & ~static_cast<std::uint32_t>(covered));
    }

    [[nodiscard]] static constexpr auto set_score(const int mask_size, const int cover) -> int {
        return ceil_table[index_of(mask_size)][index_of(cover)];
    }

    [[nodiscard]] auto greedy_steps(std::uint16_t need_mask) const -> int {
        int steps = 0;
        while (need_mask != 0) {
            int pivot = -1;
            for (int order_index = 0; order_index < letter_count; ++order_index) {
                const int letter = letter_order[index_of(order_index)];
                if (has_letter(need_mask, letter)) {
                    pivot = letter;
                    break;
                }
            }
            const int count = candidate_count[index_of(pivot)];
            const auto& candidate_row = candidates[index_of(pivot)];
            const int need_pop = popcount16(need_mask);
            int best_coverage = 0;
            int best_index = 0;
            for (int candidate_index = 0; candidate_index < count; ++candidate_index) {
                const int coverage = masked_popcount(need_mask, candidate_row[index_of(candidate_index)]);
                if (coverage > best_coverage) {
                    best_coverage = coverage;
                    best_index = candidate_index;
                    if (best_coverage == need_pop) {
                        break;
                    }
                }
            }
            need_mask = remove_letters(need_mask, candidate_row[index_of(best_index)]);
            ++steps;
        }
        return steps;
    }

    [[nodiscard]] auto greedy_upper_bound() const -> int {
        return greedy_steps(static_cast<std::uint16_t>((1U << static_cast<unsigned int>(letter_count)) - 1U));
    }

    struct BoundCandidate {
        int kind = 0;
        std::uint16_t mask = 0;
        int cover = 1;
        int denom = 1;
        int sum_weights = 0;
        int value = 0;
        int ratio = 0;
        // Zero-padded across every letter lane: water-filling only fills [0, letter_count), the rest must read zero.
        FixedArray<int, max_letters> weights{};
    };

    static constexpr int max_pool = max_bound_sets + (2 * max_value) + max_weighted_sets + 4;

    // NOLINTNEXTLINE(readability-function-cognitive-complexity): small dedupe-and-append helper keeps its validation branches in one place
    auto add_bound_candidate(FixedArray<BoundCandidate, max_pool>& pool, int& pool_count, const BoundCandidate& candidate) const -> void {
        if (candidate.kind == 0) {
            if (candidate.mask == 0U || candidate.cover <= 0) {
                return;
            }
        } else if (candidate.denom <= 0 || candidate.sum_weights <= 0) {
            return;
        }
        for (int i = 0; i < pool_count; ++i) {
            if (pool[index_of(i)].kind != candidate.kind) {
                continue;
            }
            if (candidate.kind == 0) {
                if (pool[index_of(i)].mask == candidate.mask) {
                    return;
                }
            } else {
                bool same = true;
                for (int letter = 0; letter < letter_count; ++letter) {
                    if (pool[index_of(i)].weights[index_of(letter)] != candidate.weights[index_of(letter)]) {
                        same = false;
                        break;
                    }
                }
                if (same) {
                    return;
                }
            }
        }
        if (pool_count < max_pool) {
            pool[index_of(pool_count)] = candidate;
            ++pool_count;
        }
    }

    static auto finish_candidate(BoundCandidate& candidate) -> void {
        if (candidate.kind == 0) {
            const int size = popcount16(candidate.mask);
            candidate.value = static_cast<int>(ceil_table[index_of(size)][index_of(candidate.cover)]);
            candidate.ratio = (size * ratio_scale) / candidate.cover;
        } else {
            candidate.value = (candidate.sum_weights + candidate.denom - 1) / candidate.denom;
            candidate.ratio = (candidate.sum_weights * ratio_scale) / candidate.denom;
        }
    }

    auto seed_existing_pool(FixedArray<BoundCandidate, max_pool>& pool, int& pool_count) const -> void {
        for (int set_index = 0; set_index < bound_set_count; ++set_index) {
            BoundCandidate candidate;
            if (bound_kind[index_of(set_index)] == 0) {
                candidate.kind = 0;
                candidate.mask = bound_masks[index_of(set_index)];
                candidate.cover = bound_covers[index_of(set_index)];
            } else {
                candidate.kind = 1;
                const int slot = bound_slot[index_of(set_index)];
                candidate.weights = weighted_values[index_of(slot)];
                candidate.denom = bound_denoms[index_of(set_index)];
                int sum = 0;
                for (int letter = 0; letter < letter_count; ++letter) {
                    sum += candidate.weights[index_of(letter)];
                }
                candidate.sum_weights = sum;
            }
            finish_candidate(candidate);
            add_bound_candidate(pool, pool_count, candidate);
        }
    }

    // NOLINTNEXTLINE(readability-function-cognitive-complexity): pool selection and table installation are kept in one helper for one call site
    auto apply_bound_pool(FixedArray<BoundCandidate, max_pool>& pool, const int pool_count) -> void {
        FixedArray<bool, max_pool> used{};
        weighted_slot_count = 0;
        int chosen = 0;
        const int wanted = std::min(max_bound_sets, pool_count);
        FixedArray<BoundCandidate, max_bound_sets> selected;
        for (int pick = 0; pick < wanted; ++pick) {
            int best_index = -1;
            for (int i = 0; i < pool_count; ++i) {
                if (used[index_of(i)]) {
                    continue;
                }
                if (best_index < 0) {
                    best_index = i;
                    continue;
                }
                const BoundCandidate& candidate = pool[index_of(i)];
                const BoundCandidate& current = pool[index_of(best_index)];
                if (candidate.value > current.value || (candidate.value == current.value && candidate.ratio > current.ratio)) {
                    best_index = i;
                }
            }
            if (best_index < 0) {
                break;
            }
            used[index_of(best_index)] = true;
            selected[index_of(chosen)] = pool[index_of(best_index)];
            ++chosen;
        }
        bound_set_count = chosen;
        for (int set_index = 0; set_index < chosen; ++set_index) {
            const BoundCandidate& candidate = selected[index_of(set_index)];
            if (candidate.kind == 0) {
                bound_kind[index_of(set_index)] = 0;
                bound_slot[index_of(set_index)] = 0;
                bound_masks[index_of(set_index)] = candidate.mask;
                bound_covers[index_of(set_index)] = candidate.cover;
                bound_denoms[index_of(set_index)] = 1;
                for (int value = 0; value <= max_value; ++value) {
                    bound_value[index_of(set_index)][index_of(value)] = ceil_table[index_of(value)][index_of(candidate.cover)];
                }
                bound_value[index_of(set_index)][0] = 0;
            } else {
                const int slot = weighted_slot_count;
                ++weighted_slot_count;
                bound_kind[index_of(set_index)] = 1;
                bound_slot[index_of(set_index)] = static_cast<std::uint8_t>(slot);
                bound_denoms[index_of(set_index)] = candidate.denom;
                bound_masks[index_of(set_index)] = 0;
                bound_covers[index_of(set_index)] = 1;
                weighted_values[index_of(slot)] = candidate.weights;
                auto& low_table = weight_low_tables[index_of(slot)];
                auto& high_table = weight_high_tables[index_of(slot)];
                low_table[0] = 0;
                for (unsigned int mask = 1; mask < static_cast<unsigned int>(hash_table_size); ++mask) {
                    low_table[index_of(mask)] = low_table[index_of(mask & (mask - 1U))] + candidate.weights[index_of(std::countr_zero(mask))];
                }
                high_table[0] = 0;
                for (unsigned int mask = 1; mask < static_cast<unsigned int>(dedupe_table_size); ++mask) {
                    high_table[index_of(mask)] = high_table[index_of(mask & (mask - 1U))] + candidate.weights[index_of(half_lanes + std::countr_zero(mask))];
                }
            }
        }
        ++bounds_version;
    }

    // NOLINTNEXTLINE(readability-function-cognitive-complexity): bound refinement keeps greedy subset construction together with its single scratch buffer
    auto refine_subset_bounds() -> void {
        refined_subsets = true;
        FixedArray<BoundCandidate, max_pool> pool;
        int pool_count = 0;
        seed_existing_pool(pool, pool_count);
        int existing_best = 0;
        for (int i = 0; i < pool_count; ++i) {
            existing_best = std::max(existing_best, pool[index_of(i)].value);
        }
        FixedArray<std::uint8_t, max_stickers> cov{};
        const int largest_sticker = popcount16(kept_masks[0]);
        for (int cap = 1; cap <= largest_sticker; ++cap) {
            const int cap_limit = ceil_table[index_of(letter_count)][index_of(cap)];
            if (cap_limit < existing_best) {
                continue;
            }
            std::fill_n(cov.begin(), kept_count, std::uint8_t{0});
            std::uint32_t subset = 0;
            int cover = 0;
            for (int order_index = 0; order_index < letter_count; ++order_index) {
                const int letter = letter_order[index_of(order_index)];
                const int count = candidate_count[index_of(letter)];
                const auto& ids = candidate_ids[index_of(letter)];
                bool feasible = true;
                for (int k = 0; k < count; ++k) {
                    const int covered = cov[index_of(ids[index_of(k)])];
                    if (covered >= cap) {
                        feasible = false;
                        break;
                    }
                }
                if (!feasible) {
                    continue;
                }
                subset |= 1U << static_cast<unsigned int>(letter);
                for (int k = 0; k < count; ++k) {
                    cover = std::max(cover, static_cast<int>(++cov[index_of(ids[index_of(k)])]));
                }
            }
            BoundCandidate candidate;
            candidate.kind = 0;
            candidate.mask = static_cast<std::uint16_t>(subset);
            candidate.cover = cover;
            finish_candidate(candidate);
            add_bound_candidate(pool, pool_count, candidate);
        }
        apply_bound_pool(pool, pool_count);
    }

    // NOLINTNEXTLINE(bugprone-easily-swappable-parameters): adjacent water-filling state arrays passed from one call site
    [[nodiscard]] auto water_fill_delta(const FixedArray<double, max_stickers>& sticker_rate, const FixedArray<double, max_stickers>& slack) const -> double {
        double delta = water_fill_huge;
        for (int sticker = 0; sticker < kept_count; ++sticker) {
            const double count = sticker_rate[index_of(sticker)];
            if (count > water_fill_epsilon) {
                delta = std::min(delta, slack[index_of(sticker)] / count);
            }
        }
        return delta;
    }

    // NOLINTNEXTLINE(bugprone-easily-swappable-parameters): adjacent water-filling state arrays passed from one call site
    auto water_fill_freeze(FixedArray<bool, max_letters>& active, FixedArray<double, max_stickers>& slack, FixedArray<double, max_stickers>& sticker_rate, const FixedArray<double, max_letters>& rates) const -> bool {
        bool froze = false;
        for (int sticker = 0; sticker < kept_count; ++sticker) {
            if (slack[index_of(sticker)] >= water_fill_slack_epsilon) {
                continue;
            }
            std::uint32_t mask = kept_masks[index_of(sticker)];
            while (mask != 0U) {
                const int bit = std::countr_zero(mask);
                mask &= mask - 1U;
                if (!active[index_of(bit)]) {
                    continue;
                }
                active[index_of(bit)] = false;
                froze = true;
                for (int other = 0; other < kept_count; ++other) {
                    if (has_letter(kept_masks[index_of(other)], bit)) {
                        sticker_rate[index_of(other)] -= rates[index_of(bit)];
                    }
                }
            }
        }
        return froze;
    }

    [[nodiscard]] auto run_water_fill(const FixedArray<double, max_letters>& rates, FixedArray<int, max_letters>& weights_out, int& denom_out) const -> int {
        FixedArray<double, max_letters> levels{};
        FixedArray<double, max_stickers> slack{};
        FixedArray<double, max_stickers> sticker_rate{};
        FixedArray<bool, max_letters> active{};
        for (int letter = 0; letter < letter_count; ++letter) {
            active[index_of(letter)] = true;
        }
        for (int sticker = 0; sticker < kept_count; ++sticker) {
            slack[index_of(sticker)] = 1.0;
            sticker_rate[index_of(sticker)] = 0.0;
        }
        for (int letter = 0; letter < letter_count; ++letter) {
            for (int id_index = 0; id_index < candidate_count[index_of(letter)]; ++id_index) {
                const int sticker = candidate_ids[index_of(letter)][index_of(id_index)];
                sticker_rate[index_of(sticker)] += rates[index_of(letter)];
            }
        }
        for (int stage = 0; stage <= letter_count; ++stage) {
            const double delta = water_fill_delta(sticker_rate, slack);
            if (delta > water_fill_delta_limit || delta < water_fill_epsilon) {
                break;
            }
            for (int letter = 0; letter < letter_count; ++letter) {
                if (active[index_of(letter)]) {
                    levels[index_of(letter)] += delta * rates[index_of(letter)];
                }
            }
            for (int sticker = 0; sticker < kept_count; ++sticker) {
                slack[index_of(sticker)] -= delta * sticker_rate[index_of(sticker)];
            }
            if (!water_fill_freeze(active, slack, sticker_rate, rates)) {
                break;
            }
        }
        int max_load = 0;
        int total = 0;
        for (int letter = 0; letter < letter_count; ++letter) {
            weights_out[index_of(letter)] = static_cast<int>(std::lround(levels[index_of(letter)] * weight_scale));
            total += weights_out[index_of(letter)];
        }
        for (int sticker = 0; sticker < kept_count; ++sticker) {
            int load = 0;
            std::uint32_t mask = kept_masks[index_of(sticker)];
            while (mask != 0U) {
                const int bit = std::countr_zero(mask);
                mask &= mask - 1U;
                load += weights_out[index_of(bit)];
            }
            max_load = std::max(max_load, load);
        }
        denom_out = max_load;
        return total;
    }

    // NOLINTNEXTLINE(readability-function-cognitive-complexity): weighted dual refinement runs several deterministic water-filling rate variants into one candidate pool
    auto refine_weighted_bounds() -> void {
        refined_weighted = true;
        FixedArray<BoundCandidate, max_pool> pool;
        int pool_count = 0;
        seed_existing_pool(pool, pool_count);
        FixedArray<double, max_letters> max_size{};
        FixedArray<double, max_letters> size_sum{};
        for (int sticker = 0; sticker < kept_count; ++sticker) {
            const int size = popcount16(kept_masks[index_of(sticker)]);
            std::uint32_t mask = kept_masks[index_of(sticker)];
            while (mask != 0U) {
                const int bit = std::countr_zero(mask);
                mask &= mask - 1U;
                size_sum[index_of(bit)] += static_cast<double>(size);
                max_size[index_of(bit)] = std::max(max_size[index_of(bit)], static_cast<double>(size));
            }
        }
        FixedArray<FixedArray<double, max_letters>, 4> rate_variants;
        for (int letter = 0; letter < letter_count; ++letter) {
            const double max_size_value = max_size[index_of(letter)];
            const double size_sum_value = size_sum[index_of(letter)];
            rate_variants[0][index_of(letter)] = 1.0;
            rate_variants[1][index_of(letter)] = 1.0 / (max_size_value * max_size_value);
            rate_variants[2][index_of(letter)] = 1.0 / max_size_value;
            rate_variants[3][index_of(letter)] = 1.0 / size_sum_value;
        }
        for (int variant = 0; variant < 4; ++variant) {
            BoundCandidate candidate;
            candidate.kind = 1;
            candidate.sum_weights = run_water_fill(rate_variants[index_of(variant)], candidate.weights, candidate.denom);
            finish_candidate(candidate);
            add_bound_candidate(pool, pool_count, candidate);
        }
        apply_bound_pool(pool, pool_count);
    }

    // NOLINTNEXTLINE(readability-function-cognitive-complexity): recursive branch-and-bound kernel keeps memo, bound, and refinement checks in one hot loop
    auto solve(const std::uint16_t need) -> int {
        if (need == 0) {
            return 0;
        }
        const int cached = memo[index_of(need)];
        if (cached != 0) {
            return cached - 1;
        }
        if (popcount16(need) == max_sticker) {
            unsigned int table_slot = (static_cast<std::uint32_t>(need) * hash_multiplier) >> hash_shift8;
            while (mask_table[index_of(table_slot)] != empty_slot) {
                if (mask_table[index_of(table_slot)] == need) {
                    memo[index_of(need)] = 2;
                    return 1;
                }
                table_slot = (table_slot + 1U) & hash_mask8;
            }
        }

        int pivot = -1;
        for (int order_index = 0; order_index < letter_count; ++order_index) {
            const int letter = letter_order[index_of(order_index)];
            if (has_letter(need, letter)) {
                pivot = letter;
                break;
            }
        }

        int best = std::min(popcount16(need), upper_bound);
        int lowest = full_bound(need);
        if (best == lowest) {
            memo[index_of(need)] = static_cast<std::uint8_t>(best + 1);
            return best;
        }
        int seen_version = bounds_version;
        int threshold = best - 1;
        const int count = candidate_count[index_of(pivot)];
        const auto& candidate_row = candidates[index_of(pivot)];
        for (int candidate_index = 0; candidate_index < count; ++candidate_index) {
            ++transition_counter;
            if (!refined_subsets && transition_counter >= subset_refine_trigger) {
                refine_subset_bounds();
                lowest = full_bound(need);
                if (best == lowest) {
                    memo[index_of(need)] = static_cast<std::uint8_t>(best + 1);
                    return best;
                }
                threshold = best - 1;
            }
            if (!refined_weighted && transition_counter >= weighted_refine_trigger) {
                refine_weighted_bounds();
                lowest = full_bound(need);
                if (best == lowest) {
                    memo[index_of(need)] = static_cast<std::uint8_t>(best + 1);
                    return best;
                }
                threshold = best - 1;
            }
            const std::uint16_t next_need = remove_letters(need, candidate_row[index_of(candidate_index)]);
            if (next_need == 0) {
                memo[index_of(need)] = 2;
                return 1;
            }
            int value = memo[index_of(next_need)];
            if (value == 0) {
                if (reaches_bound(next_need, threshold)) {
                    continue;
                }
                value = solve(next_need) + 1;
            }
            if (value < best) {
                best = value;
                threshold = best - 1;
            }
            if (bounds_version != seen_version) {
                seen_version = bounds_version;
                lowest = full_bound(need);
                threshold = best - 1;
            }
            if (best == lowest) {
                break;
            }
        }

        memo[index_of(need)] = static_cast<std::uint8_t>(best + 1);
        return best;
    }
};

auto collect_distinct_masks(const std::vector<std::string>& stickers, const TargetShape& shape, FixedArray<std::uint16_t, max_stickers>& raw_masks, FixedArray<std::uint8_t, max_stickers>& raw_pops, FixedArray<int, byte_lanes>& bucket_sizes) -> int {
    int raw_count = 0;
    std::uint32_t union_mask = 0;
    const std::uint32_t full_mask = (1U << static_cast<unsigned int>(shape.distinct)) - 1U;
    for (const std::string& sticker : stickers) {
        std::uint32_t mask = 0;
        for (const char letter_char : sticker) {
            mask |= static_cast<std::uint32_t>(shape.letter_bits[index_of(letter_index(letter_char))]);
        }
        if (mask == 0) {
            continue;
        }
        if (mask == full_mask) {
            return -2;
        }
        const int pop = popcount16(mask);
        raw_masks[index_of(raw_count)] = static_cast<std::uint16_t>(mask);
        raw_pops[index_of(raw_count)] = static_cast<std::uint8_t>(pop);
        ++raw_count;
        union_mask |= mask;
        ++bucket_sizes[index_of(pop)];
    }
    if (union_mask != full_mask) {
        return -1;
    }
    return raw_count;
}

auto sort_masks_by_popcount(const FixedArray<std::uint16_t, max_stickers>& raw_masks, const FixedArray<std::uint8_t, max_stickers>& raw_pops, const int raw_count, const FixedArray<int, byte_lanes>& bucket_sizes, FixedArray<std::uint16_t, max_stickers>& sorted_masks, FixedArray<std::uint8_t, max_stickers>& sorted_pops) -> void {
    FixedArray<int, byte_lanes> bucket_offsets;
    int running = 0;
    for (int pop = max_value; pop >= 1; --pop) {
        bucket_offsets[index_of(pop)] = running;
        running += bucket_sizes[index_of(pop)];
    }
    for (int raw_index = 0; raw_index < raw_count; ++raw_index) {
        const int pop = raw_pops[index_of(raw_index)];
        const std::size_t target = index_of(bucket_offsets[index_of(pop)]);
        sorted_masks[target] = raw_masks[index_of(raw_index)];
        sorted_pops[target] = static_cast<std::uint8_t>(pop);
        ++bucket_offsets[index_of(pop)];
    }
}

auto dedupe_masks(const FixedArray<std::uint16_t, max_stickers>& sorted_masks, const FixedArray<std::uint8_t, max_stickers>& sorted_pops, const int raw_count, DistinctSolver& solver) -> int {
    for (int letter = 0; letter < solver.letter_count; ++letter) {
        solver.letter_order[index_of(letter)] = letter;
        solver.candidate_count[index_of(letter)] = 0;
    }
#if STICKERS_HAS_SSE2
    fill_block<hash_table_size * sizeof(std::uint16_t)>(solver.mask_table.data(), _mm_set1_epi16(-1));
#else
    std::fill_n(solver.mask_table.begin(), hash_table_size, empty_slot);
#endif
    FixedArray<std::uint16_t, dedupe_table_size> seen;
#if STICKERS_HAS_SSE2
    fill_block<dedupe_table_size * sizeof(std::uint16_t)>(seen.data(), _mm_set1_epi16(-1));
#else
    std::fill_n(seen.begin(), dedupe_table_size, empty_slot);
#endif
    int kept = 0;
    int group_start = 0;
    int current_pop = -1;
    for (int raw_index = 0; raw_index < raw_count; ++raw_index) {
        const std::uint16_t mask = sorted_masks[index_of(raw_index)];
        const int pop = sorted_pops[index_of(raw_index)];
        if (pop != current_pop) {
            current_pop = pop;
            group_start = kept;
        }
        unsigned int slot = (static_cast<std::uint32_t>(mask) * hash_multiplier) >> hash_shift7;
        bool duplicate = false;
        while (seen[index_of(slot)] != empty_slot) {
            if (seen[index_of(slot)] == mask) {
                duplicate = true;
                break;
            }
            slot = (slot + 1U) & hash_mask7;
        }
        if (duplicate) {
            continue;
        }
        seen[index_of(slot)] = mask;
        bool dominated = false;
        for (int kept_index = 0; kept_index < group_start; ++kept_index) {
            if (DistinctSolver::remove_letters(mask, solver.kept_masks[index_of(kept_index)]) == 0) {
                dominated = true;
                break;
            }
        }
        if (dominated) {
            continue;
        }
        solver.kept_masks[index_of(kept)] = mask;
        {
            unsigned int table_slot = (static_cast<std::uint32_t>(mask) * hash_multiplier) >> hash_shift8;
            while (solver.mask_table[index_of(table_slot)] != empty_slot) {
                table_slot = (table_slot + 1U) & hash_mask8;
            }
            solver.mask_table[index_of(table_slot)] = mask;
        }
        std::uint32_t remaining = mask;
        while (remaining != 0U) {
            const int letter = std::countr_zero(remaining);
            remaining &= remaining - 1U;
            const int letter_slot = solver.candidate_count[index_of(letter)];
            solver.candidates[index_of(letter)][index_of(letter_slot)] = mask;
            solver.candidate_ids[index_of(letter)][index_of(letter_slot)] = static_cast<std::uint8_t>(kept);
            solver.candidate_count[index_of(letter)] = letter_slot + 1;
        }
        ++kept;
    }
    return kept;
}

auto select_distinct_bound_sets(DistinctSolver& solver) -> void {
    FixedArray<std::uint8_t, cover_accum_capacity> cover_accum;
    zero_block<cover_accum_capacity>(cover_accum.data());
    FixedArray<std::uint16_t, max_letters> family_masks;
    FixedArray<int, max_letters> family_covers;
    FixedArray<int, max_letters> family_values;
    std::uint16_t cumulative = 0;
    int previous_best_cover = 0;
    for (int subset_size = 1; subset_size <= solver.letter_count; ++subset_size) {
        const int letter = solver.letter_order[index_of(subset_size - 1)];
        cumulative = static_cast<std::uint16_t>(static_cast<std::uint32_t>(cumulative) | (1U << static_cast<unsigned int>(letter)));
        int best_cover = previous_best_cover;
        const int count = solver.candidate_count[index_of(letter)];
        for (int id_index = 0; id_index < count; ++id_index) {
            const int kept_index = solver.candidate_ids[index_of(letter)][index_of(id_index)];
            const int cover = ++cover_accum[index_of(kept_index)];
            best_cover = std::max(best_cover, cover);
        }
        previous_best_cover = best_cover;
        family_masks[index_of(subset_size - 1)] = cumulative;
        family_covers[index_of(subset_size - 1)] = best_cover;
        family_values[index_of(subset_size - 1)] = static_cast<int>(ceil_table[index_of(subset_size)][index_of(best_cover)]);
    }

    FixedArray<int, max_letters> pick_order;
    for (int letter = 0; letter < solver.letter_count; ++letter) {
        pick_order[index_of(letter)] = letter;
    }
    std::sort(pick_order.begin(), pick_order.begin() + solver.letter_count, [&family_values](const int left, const int right) -> bool {
        const int left_value = family_values[index_of(left)];
        const int right_value = family_values[index_of(right)];
        if (left_value != right_value) {
            return left_value > right_value;
        }
        return left > right;
    });
    solver.bound_set_count = std::min(max_bound_sets, solver.letter_count);
    for (int set_index = 0; set_index < solver.bound_set_count; ++set_index) {
        const int source = pick_order[index_of(set_index)];
        solver.bound_masks[index_of(set_index)] = family_masks[index_of(source)];
        const int cover = family_covers[index_of(source)];
        solver.bound_covers[index_of(set_index)] = cover;
        solver.bound_kind[index_of(set_index)] = 0;
        solver.bound_slot[index_of(set_index)] = 0;
        solver.bound_denoms[index_of(set_index)] = 1;
        for (int value = 0; value <= max_value; ++value) {
            solver.bound_value[index_of(set_index)][index_of(value)] = ceil_table[index_of(value)][index_of(cover)];
        }
        solver.bound_value[index_of(set_index)][0] = 0;
    }
}

auto solve_distinct(const std::vector<std::string>& stickers, const TargetShape& shape) -> int {
    const int letter_count = shape.distinct;
    const int state_count = static_cast<int>(1U << static_cast<unsigned int>(letter_count));
    FixedArray<std::uint16_t, max_stickers> raw_masks;
    FixedArray<std::uint8_t, max_stickers> raw_pops;
    FixedArray<int, byte_lanes> bucket_sizes;
    zero_block<byte_lanes * sizeof(int)>(bucket_sizes.data());
    const int raw_count = collect_distinct_masks(stickers, shape, raw_masks, raw_pops, bucket_sizes);
    if (raw_count == -2) {
        return 1;
    }
    if (raw_count < 0) {
        return -1;
    }
    FixedArray<std::uint16_t, max_stickers> sorted_masks;
    FixedArray<std::uint8_t, max_stickers> sorted_pops;
    sort_masks_by_popcount(raw_masks, raw_pops, raw_count, bucket_sizes, sorted_masks, sorted_pops);
    const std::uint32_t full_bits = (1U << static_cast<unsigned int>(letter_count)) - 1U;
    if (static_cast<int>(sorted_pops[0]) * 2 >= letter_count) {
        for (int first = 0; first < raw_count; ++first) {
            const int first_pop = sorted_pops[index_of(first)];
            if (first_pop * 2 < letter_count) {
                break;
            }
            for (int second = first + 1; second < raw_count; ++second) {
                if (first_pop + static_cast<int>(sorted_pops[index_of(second)]) < letter_count) {
                    break;
                }
                if ((static_cast<std::uint32_t>(sorted_masks[index_of(first)]) | static_cast<std::uint32_t>(sorted_masks[index_of(second)])) == full_bits) {
                    return 2;
                }
            }
        }
    }

    DistinctSolver solver;
    solver.letter_count = letter_count;
    solver.kept_count = dedupe_masks(sorted_masks, sorted_pops, raw_count, solver);
    solver.max_sticker = popcount16(solver.kept_masks[0]);
    std::sort(solver.letter_order.begin(), solver.letter_order.begin() + letter_count, [&solver](const int left, const int right) -> bool {
        return solver.candidate_count[index_of(left)] < solver.candidate_count[index_of(right)];
    });
    select_distinct_bound_sets(solver);

    const auto full_mask16 = static_cast<std::uint16_t>(state_count - 1);
    solver.upper_bound = solver.greedy_upper_bound();
    const int root_lowest = solver.full_bound(full_mask16);
    if (solver.upper_bound == root_lowest) {
        return solver.upper_bound;
    }

    clear_memo(solver.memo.data(), state_count);
    solver.memo[0] = 1;
    return solver.solve(full_mask16);
}

struct StickerProfile {
    std::uint64_t low;
    std::uint64_t high;
    int total;
};

struct CountSolver {
    int distinct = 0;
    int state_count = 1;
    FixedArray<int, max_letters> weights;
    FixedArray<int, max_letters> candidate_count;
    FixedArray<int, max_letters> letter_order;
    FixedArray<FixedArray<std::uint8_t, max_stickers>, max_letters> candidates;
    FixedArray<FixedArray<std::uint8_t, byte_lanes>, max_stickers> profile_rows;
    FixedArray<std::uint8_t, byte_lanes> sum_bound;
    FixedArray<FixedArray<std::uint8_t, byte_lanes>, max_letters> letter_bound;
    FixedArray<std::uint8_t, max_state_count> memo;
#if STICKERS_HAS_SSE2
    alignas(byte_lanes) FixedArray<__m128i, max_stickers> profile_vec;
    alignas(byte_lanes) __m128i weight_lo;
    alignas(byte_lanes) __m128i weight_hi;

    [[nodiscard]] static auto horizontal_sum(const __m128i value) -> int {
        const __m128i zero = _mm_setzero_si128();
        const __m128i sad = _mm_sad_epu8(value, zero);
        return _mm_cvtsi128_si32(_mm_add_epi64(sad, _mm_srli_si128(sad, half_lanes)));
    }

    [[nodiscard]] auto dot_index(const __m128i value) const -> int {
        const __m128i zero = _mm_setzero_si128();
        const __m128i low = _mm_madd_epi16(_mm_unpacklo_epi8(value, zero), weight_lo);
        const __m128i high = _mm_madd_epi16(_mm_unpackhi_epi8(value, zero), weight_hi);
        __m128i part = _mm_add_epi32(low, high);
        part = _mm_add_epi32(part, _mm_srli_si128(part, half_lanes));
        part = _mm_add_epi32(part, _mm_srli_si128(part, 4));
        return _mm_cvtsi128_si32(part);
    }
#endif

    [[nodiscard]] auto lower_estimate(const FixedArray<std::uint8_t, byte_lanes>& need, const int need_sum) const -> int {
        int estimate = sum_bound[index_of(need_sum)];
        for (int letter = 0; letter < distinct; ++letter) {
            const int candidate = letter_bound[index_of(letter)][need[index_of(letter)]];
            estimate = std::max(estimate, candidate);
        }
        if (estimate == 0) {
            estimate = 1;
        }
        return estimate;
    }

#if STICKERS_HAS_SSE2
    // NOLINTNEXTLINE(bugprone-easily-swappable-parameters): recursive kernel keeps state index together with its encoded vector halves from one call site
    auto solve(const int state_index, const std::uint64_t low_bits, const std::uint64_t high_bits) -> int {
        if (state_index == 0) {
            return 0;
        }
        const int cached = memo[index_of(state_index)];
        if (cached != 0) {
            return cached - 1;
        }

        const __m128i need = _mm_set_epi64x(static_cast<long long>(high_bits), static_cast<long long>(low_bits));
        FixedArray<std::uint8_t, byte_lanes> need_bytes;
        store_vector(need, need_bytes.data());
        int pivot = -1;
        for (int order_index = 0; order_index < distinct; ++order_index) {
            const int letter = letter_order[index_of(order_index)];
            if (need_bytes[index_of(letter)] > 0) {
                pivot = letter;
                break;
            }
        }

        int need_sum = 0;
        for (int letter = 0; letter < distinct; ++letter) {
            need_sum += need_bytes[index_of(letter)];
        }
        int best = need_sum;
        const int lowest = lower_estimate(need_bytes, need_sum);
        if (best == lowest) {
            memo[index_of(state_index)] = static_cast<std::uint8_t>(best + 1);
            return best;
        }

        const int count = candidate_count[index_of(pivot)];
        const auto& candidate_row = candidates[index_of(pivot)];
        for (int candidate_index = 0; candidate_index < count; ++candidate_index) {
            const auto profile_index = index_of(candidate_row[index_of(candidate_index)]);
            const __m128i next_need = _mm_subs_epu8(need, profile_vec[profile_index]);
            const int next_sum = horizontal_sum(next_need);
            if (next_sum == 0) {
                memo[index_of(state_index)] = 2;
                return 1;
            }
            if (1 + static_cast<int>(sum_bound[index_of(next_sum)]) >= best) {
                continue;
            }
            const int next_index = dot_index(next_need);
            int value = memo[index_of(next_index)];
            if (value == 0) {
                const auto next_low = static_cast<std::uint64_t>(_mm_cvtsi128_si64(next_need));
                const auto next_high = static_cast<std::uint64_t>(_mm_cvtsi128_si64(_mm_srli_si128(next_need, half_lanes)));
                value = solve(next_index, next_low, next_high) + 1;
            }
            if (value < best) {
                best = value;
                if (best == lowest) {
                    break;
                }
            }
        }

        memo[index_of(state_index)] = static_cast<std::uint8_t>(best + 1);
        return best;
    }
#else
    auto solve(const int state_index, const FixedArray<std::uint8_t, byte_lanes>& need_bytes) -> int {
        if (state_index == 0) {
            return 0;
        }
        const int cached = memo[index_of(state_index)];
        if (cached != 0) {
            return cached - 1;
        }

        int pivot = -1;
        for (int order_index = 0; order_index < distinct; ++order_index) {
            const int letter = letter_order[index_of(order_index)];
            if (need_bytes[index_of(letter)] > 0) {
                pivot = letter;
                break;
            }
        }

        int need_sum = 0;
        for (int letter = 0; letter < distinct; ++letter) {
            need_sum += need_bytes[index_of(letter)];
        }
        int best = need_sum;
        const int lowest = lower_estimate(need_bytes, need_sum);
        if (best == lowest) {
            memo[index_of(state_index)] = static_cast<std::uint8_t>(best + 1);
            return best;
        }

        const int count = candidate_count[index_of(pivot)];
        const auto& candidate_row = candidates[index_of(pivot)];
        for (int candidate_index = 0; candidate_index < count; ++candidate_index) {
            const auto& profile = profile_rows[candidate_row[index_of(candidate_index)]];
            FixedArray<std::uint8_t, byte_lanes> next_need;
            int next_sum = 0;
            int next_index = 0;
            for (int letter = 0; letter < distinct; ++letter) {
                const int value = std::max(static_cast<int>(need_bytes[index_of(letter)]) - static_cast<int>(profile[index_of(letter)]), 0);
                next_need[index_of(letter)] = static_cast<std::uint8_t>(value);
                next_sum += value;
                next_index += value * weights[index_of(letter)];
            }
            if (next_sum == 0) {
                memo[index_of(state_index)] = 2;
                return 1;
            }
            if (1 + static_cast<int>(sum_bound[index_of(next_sum)]) >= best) {
                continue;
            }
            int value = memo[index_of(next_index)];
            if (value == 0) {
                value = solve(next_index, next_need) + 1;
            }
            if (value < best) {
                best = value;
                if (best == lowest) {
                    break;
                }
            }
        }

        memo[index_of(state_index)] = static_cast<std::uint8_t>(best + 1);
        return best;
    }
#endif
};

// NOLINTNEXTLINE(readability-function-cognitive-complexity): single-pass profile collection with open-addressing dedupe kept together
auto collect_profiles(const std::vector<std::string>& stickers, const TargetShape& shape, FixedArray<StickerProfile, max_stickers>& profiles) -> int {
    int profile_count = 0;
    std::uint32_t union_mask = 0;
    FixedArray<std::uint8_t, dedupe_table_size> seen;
    zero_block<dedupe_table_size>(seen.data());
    for (const std::string& sticker : stickers) {
        FixedArray<std::uint8_t, byte_lanes> row;
        zero_block<byte_lanes>(row.data());
        int total = 0;
        for (const char letter_char : sticker) {
            const int slot = shape.slot_of[index_of(letter_index(letter_char))];
            if (slot < 0) {
                continue;
            }
            auto& count = row[index_of(slot)];
            if (count < shape.caps[index_of(slot)]) {
                if (count == 0) {
                    union_mask |= 1U << static_cast<unsigned int>(slot);
                }
                ++count;
                ++total;
            }
        }
        if (total == 0) {
            continue;
        }
        if (total == shape.target_length) {
            return -2;
        }
        StickerProfile current;
        current.total = total;
#if STICKERS_HAS_SSE2
        const __m128i row_vector = _mm_loadu_si128(reinterpret_cast<const __m128i*>(row.data()));
        current.low = static_cast<std::uint64_t>(_mm_cvtsi128_si64(row_vector));
        current.high = static_cast<std::uint64_t>(_mm_cvtsi128_si64(_mm_srli_si128(row_vector, half_lanes)));
#else
        std::memcpy(&current.low, row.data(), sizeof(current.low));
        std::memcpy(&current.high, row.data() + half_lanes, sizeof(current.high));
#endif
        auto slot = static_cast<unsigned int>(((current.low * hash_multiplier64) ^ current.high) >> profile_hash_shift);
        bool duplicate = false;
        while (seen[index_of(slot)] != 0) {
            const int index = static_cast<int>(seen[index_of(slot)]) - 1;
            if (profiles[index_of(index)].low == current.low && profiles[index_of(index)].high == current.high) {
                duplicate = true;
                break;
            }
            slot = (slot + 1U) & hash_mask7;
        }
        if (duplicate) {
            continue;
        }
        seen[index_of(slot)] = static_cast<std::uint8_t>(profile_count + 1);
        profiles[index_of(profile_count)] = current;
        ++profile_count;
    }
    const std::uint32_t full_mask = (1U << static_cast<unsigned int>(shape.distinct)) - 1U;
    if (union_mask != full_mask) {
        return -1;
    }
    return profile_count;
}

auto prune_profiles(const FixedArray<StickerProfile, max_stickers>& source, const int profile_count, FixedArray<StickerProfile, max_stickers>& output) -> int {
    FixedArray<int, byte_lanes> bucket_sizes;
    zero_block<byte_lanes * sizeof(int)>(bucket_sizes.data());
    for (int index = 0; index < profile_count; ++index) {
        ++bucket_sizes[source[index_of(index)].total];
    }
    FixedArray<int, byte_lanes> bucket_offsets;
    int running = 0;
    for (int total = max_value; total >= 1; --total) {
        bucket_offsets[index_of(total)] = running;
        running += bucket_sizes[index_of(total)];
    }
    FixedArray<StickerProfile, max_stickers> sorted;
    for (int index = 0; index < profile_count; ++index) {
        const int total = source[index_of(index)].total;
        sorted[index_of(bucket_offsets[index_of(total)])] = source[index_of(index)];
        ++bucket_offsets[index_of(total)];
    }
    int final_count = 0;
    for (int candidate_index = 0; candidate_index < profile_count; ++candidate_index) {
        const StickerProfile& target = sorted[index_of(candidate_index)];
        bool dominated = false;
        for (int kept_index = 0; kept_index < final_count; ++kept_index) {
            const StickerProfile& other = output[index_of(kept_index)];
            if (other.total == target.total) {
                break;
            }
            if (bytes_at_most(target.low, other.low) && bytes_at_most(target.high, other.high)) {
                dominated = true;
                break;
            }
        }
        if (!dominated) {
            output[index_of(final_count)] = target;
            ++final_count;
        }
    }
    return final_count;
}

auto configure_weights(CountSolver& solver, const TargetShape& shape) -> void {
    for (int letter = 0; letter < shape.distinct; ++letter) {
        solver.weights[index_of(letter)] = solver.state_count;
        solver.state_count *= static_cast<int>(shape.caps[index_of(letter)]) + 1;
    }
}

auto configure_profile_tables(CountSolver& solver, const TargetShape& shape, const FixedArray<StickerProfile, max_stickers>& profiles, const int final_count, FixedArray<int, byte_lanes>& max_letter_cover) -> void {
    for (int letter = 0; letter < shape.distinct; ++letter) {
        solver.letter_order[index_of(letter)] = letter;
        solver.candidate_count[index_of(letter)] = 0;
    }
    for (int profile_index = 0; profile_index < final_count; ++profile_index) {
        const StickerProfile& profile = profiles[index_of(profile_index)];
        FixedArray<std::uint8_t, byte_lanes> row;
#if STICKERS_HAS_SSE2
        const __m128i profile_vector = _mm_set_epi64x(static_cast<long long>(profile.high), static_cast<long long>(profile.low));
        solver.profile_vec[index_of(profile_index)] = profile_vector;
        _mm_storeu_si128(reinterpret_cast<__m128i*>(row.data()), profile_vector);
#else
        std::memcpy(row.data(), &profile.low, sizeof(profile.low));
        std::memcpy(row.data() + half_lanes, &profile.high, sizeof(profile.high));
        solver.profile_rows[index_of(profile_index)] = row;
#endif
        for (int letter = 0; letter < shape.distinct; ++letter) {
            const int count = row[index_of(letter)];
            if (count > 0) {
                max_letter_cover[index_of(letter)] = std::max(max_letter_cover[index_of(letter)], count);
                auto& candidate_column = solver.candidates[index_of(letter)];
                const int slot = solver.candidate_count[index_of(letter)];
                candidate_column[index_of(slot)] = static_cast<std::uint8_t>(profile_index);
                solver.candidate_count[index_of(letter)] = slot + 1;
            }
        }
    }
    std::sort(solver.letter_order.begin(), solver.letter_order.begin() + shape.distinct, [&solver](const int left, const int right) -> bool {
        return solver.candidate_count[index_of(left)] < solver.candidate_count[index_of(right)];
    });
}

auto configure_bound_tables(CountSolver& solver, const TargetShape& shape, const FixedArray<int, byte_lanes>& max_letter_cover, const int max_total_cover) -> void {
    for (int value = 0; value <= max_value; ++value) {
        solver.sum_bound[index_of(value)] = ceil_table[index_of(value)][index_of(max_total_cover)];
    }
    solver.sum_bound[0] = 0;
    for (int letter = 0; letter < shape.distinct; ++letter) {
        const int cover = std::max(max_letter_cover[index_of(letter)], 1);
        for (int value = 0; value <= max_value; ++value) {
            solver.letter_bound[index_of(letter)][index_of(value)] = ceil_table[index_of(value)][index_of(cover)];
        }
    }
}

#if STICKERS_HAS_SSE2
auto prepare_weight_vectors(CountSolver& solver) -> void {
    FixedArray<std::int16_t, half_lanes> weight_low;
    FixedArray<std::int16_t, half_lanes> weight_high;
    for (int letter = 0; letter < half_lanes; ++letter) {
        const int low_value = letter < solver.distinct ? solver.weights[index_of(letter)] : 0;
        const int high_value = letter + half_lanes < solver.distinct ? solver.weights[index_of(letter + half_lanes)] : 0;
        weight_low[index_of(letter)] = static_cast<std::int16_t>(low_value);
        weight_high[index_of(letter)] = static_cast<std::int16_t>(high_value);
    }
    load_vector(weight_low.data(), solver.weight_lo);
    load_vector(weight_high.data(), solver.weight_hi);
}
#endif

auto solve_general(const std::vector<std::string>& stickers, const TargetShape& shape) -> int {
    FixedArray<StickerProfile, max_stickers> raw_profiles;
    const int collected = collect_profiles(stickers, shape, raw_profiles);
    if (collected == -2) {
        return 1;
    }
    if (collected < 0) {
        return -1;
    }
    FixedArray<StickerProfile, max_stickers> profiles;
    const int final_count = prune_profiles(raw_profiles, collected, profiles);

    CountSolver solver;
    solver.distinct = shape.distinct;
    configure_weights(solver, shape);
    FixedArray<int, byte_lanes> max_letter_cover;
    zero_block<byte_lanes * sizeof(int)>(max_letter_cover.data());
    configure_profile_tables(solver, shape, profiles, final_count, max_letter_cover);
    configure_bound_tables(solver, shape, max_letter_cover, std::max(profiles[0].total, 1));

    clear_memo(solver.memo.data(), solver.state_count);
    solver.memo[0] = 1;

    FixedArray<std::uint8_t, byte_lanes> full_need;
    zero_block<byte_lanes>(full_need.data());
    for (int letter = 0; letter < shape.distinct; ++letter) {
        full_need[index_of(letter)] = shape.caps[index_of(letter)];
    }

#if STICKERS_HAS_SSE2
    prepare_weight_vectors(solver);
    __m128i full_vector = _mm_setzero_si128();
    load_vector(full_need.data(), full_vector);
    const auto full_low = static_cast<std::uint64_t>(_mm_cvtsi128_si64(full_vector));
    const auto full_high = static_cast<std::uint64_t>(_mm_cvtsi128_si64(_mm_srli_si128(full_vector, half_lanes)));
    return solver.solve(solver.state_count - 1, full_low, full_high);
#else
    return solver.solve(solver.state_count - 1, full_need);
#endif
}

}  // namespace

class Solution {
public:
    auto minStickers(std::vector<std::string>& stickers, std::string target) -> int {  // NOLINT(readability-convert-member-functions-to-static,performance-unnecessary-value-param): LeetCode template requires a non-static member function with a by-value parameter
        if (target.empty()) {
            return 0;
        }
        TargetShape shape;
        analyze_target(target, shape);
        const int target_length = static_cast<int>(target.size());
        if (shape.distinct == target_length) {
            return solve_distinct(stickers, shape);
        }
        return solve_general(stickers, shape);
    }
};
