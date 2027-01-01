#include <algorithm>
#include <array>
#include <bit>
#include <cstddef>
#include <cstdint>
#include <string>
#include <vector>

#if defined(__SSE2__) || defined(_M_X64)
#include <emmintrin.h>
#define OPT_936_HAS_SSE2 1  // NOLINT(cppcoreguidelines-macro-usage): cross-compiler feature selection for conditional compilation
#else
#define OPT_936_HAS_SSE2 0  // NOLINT(cppcoreguidelines-macro-usage): cross-compiler feature selection for conditional compilation
#endif

#if (defined(__clang__) || defined(__GNUC__)) && (defined(__x86_64__) || defined(__i386__))
#include <cpuid.h>
#include <immintrin.h>
#define OPT_936_HAS_AVX2_TARGET 1  // NOLINT(cppcoreguidelines-macro-usage): cross-compiler feature selection for conditional compilation
#else
#define OPT_936_HAS_AVX2_TARGET 0  // NOLINT(cppcoreguidelines-macro-usage): cross-compiler feature selection for conditional compilation
#endif

namespace {

constexpr int kMaxLength = 1000;
constexpr int kWordBits = 64;
constexpr unsigned kWordShift = 6U;
constexpr unsigned kWordMask = 63U;
constexpr int kMaxWords = ((kMaxLength + static_cast<int>(kWordMask)) / kWordBits) + 1;
constexpr int kLetterSlots = 27;
constexpr int kSseBytes = 16;
constexpr int kSseLanes = 8;
constexpr int kAvxBytes = 32;
constexpr int kAvxLanes = 16;
constexpr int kAvxStride2 = kAvxLanes * 2;
constexpr int kAvxStride3 = kAvxLanes * 3;
constexpr int kBulkLanes = 64;
constexpr int kSadScale = 255;
constexpr int kByteValues = 256;
constexpr unsigned kBitsPerByte = 8U;
constexpr unsigned kLowByteMask = 0xFFU;
constexpr unsigned kLanePairMask = 3U;
constexpr unsigned kLanePairShift = 2U;
constexpr unsigned kCpuidLeafExtended = 7U;
constexpr unsigned kCpuidOsxsaveBit = 27U;
constexpr unsigned kCpuidAvxBit = 28U;
constexpr unsigned kCpuidAvx2Bit = 5U;
constexpr std::uint16_t kReadySentinel = 0xFFFFU;
constexpr std::uint64_t kAllOnes = ~std::uint64_t{0};
constexpr std::size_t kMaskStride = static_cast<std::size_t>(kMaxLength);
constexpr std::size_t kMaskTableSize = static_cast<std::size_t>(kLetterSlots) * kMaskStride;

constexpr auto word_index(const int position) -> int {
    return static_cast<int>(static_cast<unsigned>(position) >> kWordShift);
}

constexpr auto word_offset(const int position) -> int {
    return static_cast<int>(static_cast<unsigned>(position) & kWordMask);
}

constexpr auto letter_slot(const char original) -> int {
    const int code = static_cast<unsigned char>(original);
    return (code >= 'a' && code <= 'z') ? code - 'a' : kLetterSlots - 1;
}

constexpr auto make_popcount_table() -> std::array<std::uint8_t, kByteValues> {
    std::array<std::uint8_t, kByteValues> table{};
    auto* const table_data = table.data();
    for (unsigned value = 1U; value < static_cast<unsigned>(kByteValues); ++value) {
        table_data[value] = static_cast<std::uint8_t>(table_data[value >> 1U] + (value & 1U));
    }
    return table;
}

constexpr std::array<std::uint8_t, kByteValues> popcount8 = make_popcount_table();

constexpr auto count_bits_16(const unsigned value) -> int {
    const auto* const table = popcount8.data();
    return static_cast<int>(table[value & kLowByteMask]) + static_cast<int>(table[(value >> kBitsPerByte) & kLowByteMask]);
}

struct RangeSpec {
    int first_window;
    int last_exclusive;
    int mask_offset;
};

struct UpdateCursor {
    int window;
    int mask_offset;
};

struct Workspace {  // NOLINT(cppcoreguidelines-pro-type-member-init): scratch buffers are explicitly initialized before use; zero-initializing the 55 KB mask table per call would add fixed overhead
    std::array<std::uint16_t, kMaxLength + 2> remaining;
    std::array<std::uint8_t, kMaxLength + 2> state;
    std::array<std::uint16_t, kMaxLength + 2> pending;
    std::array<std::uint64_t, kMaxWords> alive;
    std::array<char, kMaxLength + 2> rev_stamp;
    std::array<std::uint16_t, kMaskTableSize> mismatch_masks;
    std::array<std::uint8_t, kLetterSlots> mask_built;
    std::array<std::uint64_t, kLetterSlots> block_masks;
    std::array<int, kMaxLength + 2> order;
    std::string* target = nullptr;
    int stamp_length = 0;
    int target_length = 0;
    int window_count = 0;
    int order_size = 0;
    int tail = 0;
    int covered = 0;
    bool use_avx2 = false;
};

}  // namespace

class Solution {
public:
    auto movesToStamp(std::string stamp, std::string target) -> std::vector<int> {  // NOLINT(readability-convert-member-functions-to-static,performance-unnecessary-value-param): LeetCode template requires non-static member with by-value parameters
        const std::size_t stamp_size = stamp.size();
        const std::size_t target_size = target.size();
        if (stamp_size == 0 || target_size < stamp_size || target_size > static_cast<std::size_t>(kMaxLength)) {
            return {};
        }

        Workspace work;
        work.target = &target;
        work.stamp_length = static_cast<int>(stamp_size);
        work.target_length = static_cast<int>(target_size);
        work.window_count = work.target_length - work.stamp_length + 1;
        auto* const rev_stamp = work.rev_stamp.data();
        for (int offset = 0; offset < work.stamp_length; ++offset) {
            rev_stamp[offset] = stamp[static_cast<std::size_t>(work.stamp_length - 1 - offset)];
        }
        std::fill_n(work.mask_built.data(), kLetterSlots, std::uint8_t{0});
#if OPT_936_HAS_AVX2_TARGET
        work.use_avx2 = cpu_has_avx2_cached();
        if (work.use_avx2) {
            compute_initial_remaining_avx2(work, stamp, target);
        } else {
            compute_initial_remaining(work, stamp, target);
        }
#else
        compute_initial_remaining(work, stamp, target);
#endif
        initialize_alive(work);
        seed_ready_windows(work);
        run_reverse_sweep(work);
        if (work.covered != work.target_length) {
            return {};
        }

        const auto* const order = work.order.data();
        std::vector<int> result(static_cast<std::size_t>(work.order_size));
        for (int i = 0; i < work.order_size; ++i) {
            result[static_cast<std::size_t>(i)] = order[work.order_size - 1 - i];
        }
        return result;
    }

private:
#if OPT_936_HAS_AVX2_TARGET
    static auto cpu_has_avx2() -> bool {
        unsigned eax = 0;
        unsigned ebx = 0;
        unsigned ecx = 0;
        unsigned edx = 0;
        if (__get_cpuid(1, &eax, &ebx, &ecx, &edx) == 0) {
            return false;
        }
        const bool has_osxsave = (ecx & (1U << kCpuidOsxsaveBit)) != 0U;
        const bool has_avx = (ecx & (1U << kCpuidAvxBit)) != 0U;
        if (!has_osxsave || !has_avx) {
            return false;
        }
        if (__get_cpuid_count(kCpuidLeafExtended, 0U, &eax, &ebx, &ecx, &edx) == 0) {
            return false;
        }
        return (ebx & (1U << kCpuidAvx2Bit)) != 0U;
    }

    static auto cpu_has_avx2_cached() -> bool {
        static const bool supported = cpu_has_avx2();
        return supported;
    }
#endif

    static auto compute_initial_remaining(Workspace& work, const std::string& stamp, const std::string& target) -> void {
        auto* const remaining = work.remaining.data();
        const char* const stamp_data = stamp.data();
        const char* const target_data = target.data();
        const int stamp_length = work.stamp_length;
        const int window_count = work.window_count;
        for (int start = 0; start < window_count; ++start) {
            int matches = 0;
            int offset = 0;
#if OPT_936_HAS_SSE2
            if (stamp_length >= kSseBytes) {
                __m128i total = _mm_setzero_si128();
                const __m128i zero = _mm_setzero_si128();
                const char* const target_slice = target_data + start;
                for (; offset + kSseBytes <= stamp_length; offset += kSseBytes) {
                    const __m128i stamp_chunk = _mm_loadu_si128(reinterpret_cast<const __m128i*>(stamp_data + offset));
                    const __m128i target_chunk = _mm_loadu_si128(reinterpret_cast<const __m128i*>(target_slice + offset));
                    const __m128i equal_bytes = _mm_cmpeq_epi8(stamp_chunk, target_chunk);
                    total = _mm_add_epi64(total, _mm_sad_epu8(equal_bytes, zero));
                }
                alignas(kSseBytes) std::array<std::uint64_t, 2> lanes{};
                _mm_store_si128(reinterpret_cast<__m128i*>(lanes.data()), total);
                const auto* const lane_data = lanes.data();
                matches = static_cast<int>((lane_data[0] + lane_data[1]) / kSadScale);
                const int tail_length = stamp_length - offset;
                if (tail_length != 0) {
                    const int back = stamp_length - kSseBytes;
                    const __m128i stamp_chunk = _mm_loadu_si128(reinterpret_cast<const __m128i*>(stamp_data + back));
                    const __m128i target_chunk = _mm_loadu_si128(reinterpret_cast<const __m128i*>(target_slice + back));
                    const unsigned mask = static_cast<unsigned>(_mm_movemask_epi8(_mm_cmpeq_epi8(stamp_chunk, target_chunk))) >> static_cast<unsigned>(kSseBytes - tail_length);
                    matches += count_bits_16(mask);
                }
                offset = stamp_length;
            }
#endif
            for (; offset < stamp_length; ++offset) {
                matches += static_cast<int>(target_data[start + offset] == stamp_data[offset]);
            }
            remaining[start] = static_cast<std::uint16_t>(stamp_length - matches);
        }
    }

#if OPT_936_HAS_AVX2_TARGET
    __attribute__((target("avx2"))) static auto compute_initial_remaining_avx2(Workspace& work, const std::string& stamp, const std::string& target) -> void {
        auto* const remaining = work.remaining.data();
        const char* const stamp_data = stamp.data();
        const char* const target_data = target.data();
        const int stamp_length = work.stamp_length;
        const int window_count = work.window_count;
        for (int start = 0; start < window_count; ++start) {
            int matches = 0;
            int offset = 0;
            const char* const target_slice = target_data + start;
            if (stamp_length >= kAvxBytes) {
                __m256i total = _mm256_setzero_si256();
                const __m256i zero = _mm256_setzero_si256();
                for (; offset + kAvxBytes <= stamp_length; offset += kAvxBytes) {
                    const __m256i stamp_chunk = _mm256_loadu_si256(reinterpret_cast<const __m256i*>(stamp_data + offset));
                    const __m256i target_chunk = _mm256_loadu_si256(reinterpret_cast<const __m256i*>(target_slice + offset));
                    const __m256i equal_bytes = _mm256_cmpeq_epi8(stamp_chunk, target_chunk);
                    total = _mm256_add_epi64(total, _mm256_sad_epu8(equal_bytes, zero));
                }
                alignas(kAvxBytes) std::array<std::uint64_t, 4> lanes{};
                _mm256_store_si256(reinterpret_cast<__m256i*>(lanes.data()), total);
                const auto* const lane_data = lanes.data();
                matches = static_cast<int>(((lane_data[0] + lane_data[1]) + (lane_data[2] + lane_data[3])) / kSadScale);
            }
            if (offset + kSseBytes <= stamp_length) {
                const __m128i zero = _mm_setzero_si128();
                const __m128i stamp_chunk = _mm_loadu_si128(reinterpret_cast<const __m128i*>(stamp_data + offset));
                const __m128i target_chunk = _mm_loadu_si128(reinterpret_cast<const __m128i*>(target_slice + offset));
                const __m128i equal_bytes = _mm_cmpeq_epi8(stamp_chunk, target_chunk);
                const __m128i sad = _mm_sad_epu8(equal_bytes, zero);
                alignas(kSseBytes) std::array<std::uint64_t, 2> lanes{};
                _mm_store_si128(reinterpret_cast<__m128i*>(lanes.data()), sad);
                const auto* const lane_data = lanes.data();
                matches += static_cast<int>((lane_data[0] + lane_data[1]) / kSadScale);
                offset += kSseBytes;
            }
            if (stamp_length >= kSseBytes) {
                const int tail_length = stamp_length - offset;
                if (tail_length != 0) {
                    const int back = stamp_length - kSseBytes;
                    const __m128i stamp_chunk = _mm_loadu_si128(reinterpret_cast<const __m128i*>(stamp_data + back));
                    const __m128i target_chunk = _mm_loadu_si128(reinterpret_cast<const __m128i*>(target_slice + back));
                    const unsigned mask = static_cast<unsigned>(_mm_movemask_epi8(_mm_cmpeq_epi8(stamp_chunk, target_chunk))) >> static_cast<unsigned>(kSseBytes - tail_length);
                    matches += count_bits_16(mask);
                }
                offset = stamp_length;
            }
            for (; offset < stamp_length; ++offset) {
                matches += static_cast<int>(target_data[start + offset] == stamp_data[offset]);
            }
            remaining[start] = static_cast<std::uint16_t>(stamp_length - matches);
        }
    }
#endif

    static auto initialize_alive(Workspace& work) -> void {
        auto* const alive = work.alive.data();
        const int full_words = word_index(work.target_length);
        for (int word = 0; word < full_words; ++word) {
            alive[word] = kAllOnes;
        }
        const int tail_bits = word_offset(work.target_length);
        if (tail_bits != 0) {
            alive[full_words] = (std::uint64_t{1} << static_cast<unsigned>(tail_bits)) - 1U;
        }
    }

    static auto seed_ready_windows(Workspace& work) -> void {
        auto* const remaining = work.remaining.data();
        auto* const state = work.state.data();
        auto* const pending = work.pending.data();
        const int window_count = work.window_count;
        std::fill_n(state, static_cast<std::size_t>(window_count), std::uint8_t{0});
        for (int start = 0; start < window_count; ++start) {
            if (remaining[start] == 0) {
                state[start] = 1;
                remaining[start] = kReadySentinel;
                pending[work.tail++] = static_cast<std::uint16_t>(start);
            }
        }
    }

    static auto run_reverse_sweep(Workspace& work) -> void {
        auto* const pending = work.pending.data();
        auto* const state = work.state.data();
        auto* const order = work.order.data();
        int head = 0;
        while (head < work.tail) {
            const int start = pending[head++];
            state[start] = 2;
            order[work.order_size++] = start;
            clear_window(work, start);
        }
    }

    static auto clear_window(Workspace& work, int start) -> void {
        auto* const alive = work.alive.data();
        const int end = start + work.stamp_length;
        const int first_word = word_index(start);
        const int last_word = word_index(end - 1);
        for (int word = first_word; word <= last_word; ++word) {
            std::uint64_t bits = alive[word];
            if (word == first_word) {
                bits &= kAllOnes << static_cast<unsigned>(word_offset(start));
            }
            if (word == last_word) {
                const int end_bit = word_offset(end);
                if (end_bit != 0) {
                    bits &= (std::uint64_t{1} << static_cast<unsigned>(end_bit)) - 1U;
                }
            }
            while (bits != 0) {
                const int bit = std::countr_zero(bits);
                bits &= bits - 1;
                const int index = (word * kWordBits) + bit;
                alive[word] &= ~(std::uint64_t{1} << static_cast<unsigned>(bit));
                cover_range(work, index);
            }
        }
    }

    static auto build_mask_row(Workspace& work, char original) -> const std::uint16_t* {
        const int letter = letter_slot(original);
        auto* const built = work.mask_built.data();
        auto* const table = work.mismatch_masks.data();
        std::uint16_t* const row = table + (static_cast<std::size_t>(letter) * kMaskStride);
        if (built[letter] == 0) {
            std::uint64_t blocks = 0;
            const auto* const rev_stamp = work.rev_stamp.data();
            for (int offset = 0; offset < work.stamp_length; ++offset) {
                const auto mismatch = static_cast<std::uint16_t>(rev_stamp[offset] != original);
                row[offset] = mismatch;
                blocks |= static_cast<std::uint64_t>(mismatch) << static_cast<unsigned>(word_index(offset));
            }
            auto* const block_masks = work.block_masks.data();
            block_masks[letter] = blocks;
            built[letter] = 1;
        }
        return row;
    }

    static auto cover_range(Workspace& work, int index) -> void {
        std::string& target = *work.target;
        const char original = target[static_cast<std::size_t>(index)];
        target[static_cast<std::size_t>(index)] = '?';
        ++work.covered;

        const int letter = letter_slot(original);
        const std::uint16_t* const mask_row = build_mask_row(work, original);

        const int stamp_length = work.stamp_length;
        const int first_start = index + 1 >= stamp_length ? index + 1 - stamp_length : 0;
        const int last_start = std::min(index, work.window_count - 1);
        const int mask_offset = first_start + stamp_length - 1 - index;
        const int mask_end = mask_offset + (last_start - first_start);

        const auto block_lo = static_cast<unsigned>(word_index(mask_offset));
        const auto block_hi = static_cast<unsigned>(word_index(mask_end));
        const unsigned block_span = block_hi - block_lo + 1U;
        const auto* const block_masks = work.block_masks.data();
        const std::uint64_t block_bits = (block_masks[letter] >> block_lo) & ((std::uint64_t{1} << block_span) - 1U);
        if (block_bits == 0) {
            return;
        }

        const RangeSpec range{.first_window = first_start, .last_exclusive = last_start + 1, .mask_offset = mask_offset};
#if OPT_936_HAS_AVX2_TARGET
        if (work.use_avx2) {
            update_range_avx2(work, range, mask_row);
            return;
        }
#endif
        update_range_sse2(work, range, mask_row);
    }

    static auto update_range_sse2(Workspace& work, const RangeSpec& range, const std::uint16_t* mask_row) -> void {
        auto* const remaining = work.remaining.data();
        int start = range.first_window;
        int mask_offset = range.mask_offset;
#if OPT_936_HAS_SSE2
        const int last_exclusive = range.last_exclusive;
        const __m128i zero = _mm_setzero_si128();
        for (; start + kSseLanes <= last_exclusive; start += kSseLanes, mask_offset += kSseLanes) {
            const __m128i inc = _mm_loadu_si128(reinterpret_cast<const __m128i*>(mask_row + mask_offset));
            __m128i current = _mm_loadu_si128(reinterpret_cast<const __m128i*>(remaining + start));
            current = _mm_sub_epi16(current, inc);
            _mm_storeu_si128(reinterpret_cast<__m128i*>(remaining + start), current);
            const auto mask = static_cast<unsigned>(_mm_movemask_epi8(_mm_cmpeq_epi16(current, zero)));
            if (mask != 0U) {
                for (int lane = 0; lane < kSseLanes; ++lane) {
                    if (((mask >> (static_cast<unsigned>(lane) * kLanePairShift)) & kLanePairMask) != 0U) {
                        enqueue_window(work, start + lane);
                    }
                }
            }
        }
#endif
        for (; start < range.last_exclusive; ++start, ++mask_offset) {
            const auto left = static_cast<std::uint16_t>(remaining[start] - mask_row[mask_offset]);
            if (left == 0) {
                enqueue_window(work, start);
            } else {
                remaining[start] = left;
            }
        }
    }

    static auto enqueue_window(Workspace& work, int window) -> void {
        auto* const remaining = work.remaining.data();
        auto* const state = work.state.data();
        auto* const pending = work.pending.data();
        remaining[window] = kReadySentinel;
        if (state[window] == 0) {
            state[window] = 1;
            pending[work.tail++] = static_cast<std::uint16_t>(window);
        }
    }

#if OPT_936_HAS_AVX2_TARGET
    __attribute__((target("avx2"))) static auto enqueue_ready_avx2(Workspace& work, int chunk_start, __m256i current) -> void {
        const auto mask = static_cast<unsigned>(_mm256_movemask_epi8(_mm256_cmpeq_epi16(current, _mm256_setzero_si256())));
        if (mask == 0U) {
            return;
        }
        for (int lane = 0; lane < kAvxLanes; ++lane) {
            if (((mask >> (static_cast<unsigned>(lane) * kLanePairShift)) & kLanePairMask) != 0U) {
                enqueue_window(work, chunk_start + lane);
            }
        }
    }

    __attribute__((target("avx2"))) static auto update_bulk_avx2(Workspace& work, const RangeSpec& range, const std::uint16_t* mask_row, UpdateCursor& cursor) -> void {
        auto* const remaining = work.remaining.data();
        const __m256i zero = _mm256_setzero_si256();
        for (; cursor.window + kBulkLanes <= range.last_exclusive; cursor.window += kBulkLanes, cursor.mask_offset += kBulkLanes) {
            const int start = cursor.window;
            const int mask_offset = cursor.mask_offset;
            __m256i current0 = _mm256_loadu_si256(reinterpret_cast<const __m256i*>(remaining + start));
            __m256i current1 = _mm256_loadu_si256(reinterpret_cast<const __m256i*>(remaining + start + kAvxLanes));
            __m256i current2 = _mm256_loadu_si256(reinterpret_cast<const __m256i*>(remaining + start + kAvxStride2));
            __m256i current3 = _mm256_loadu_si256(reinterpret_cast<const __m256i*>(remaining + start + kAvxStride3));
            current0 = _mm256_sub_epi16(current0, _mm256_loadu_si256(reinterpret_cast<const __m256i*>(mask_row + mask_offset)));
            current1 = _mm256_sub_epi16(current1, _mm256_loadu_si256(reinterpret_cast<const __m256i*>(mask_row + mask_offset + kAvxLanes)));
            current2 = _mm256_sub_epi16(current2, _mm256_loadu_si256(reinterpret_cast<const __m256i*>(mask_row + mask_offset + kAvxStride2)));
            current3 = _mm256_sub_epi16(current3, _mm256_loadu_si256(reinterpret_cast<const __m256i*>(mask_row + mask_offset + kAvxStride3)));
            _mm256_storeu_si256(reinterpret_cast<__m256i*>(remaining + start), current0);
            _mm256_storeu_si256(reinterpret_cast<__m256i*>(remaining + start + kAvxLanes), current1);
            _mm256_storeu_si256(reinterpret_cast<__m256i*>(remaining + start + kAvxStride2), current2);
            _mm256_storeu_si256(reinterpret_cast<__m256i*>(remaining + start + kAvxStride3), current3);
            const __m256i any_ready = _mm256_or_si256(
                _mm256_or_si256(_mm256_cmpeq_epi16(current0, zero), _mm256_cmpeq_epi16(current1, zero)),
                _mm256_or_si256(_mm256_cmpeq_epi16(current2, zero), _mm256_cmpeq_epi16(current3, zero)));
            if (_mm256_testz_si256(any_ready, any_ready) == 0) {
                enqueue_ready_avx2(work, start, current0);
                enqueue_ready_avx2(work, start + kAvxLanes, current1);
                enqueue_ready_avx2(work, start + kAvxStride2, current2);
                enqueue_ready_avx2(work, start + kAvxStride3, current3);
            }
        }
    }

    __attribute__((target("avx2"))) static auto update_range_avx2(Workspace& work, const RangeSpec& range, const std::uint16_t* mask_row) -> void {
        auto* const remaining = work.remaining.data();
        UpdateCursor cursor{.window = range.first_window, .mask_offset = range.mask_offset};
        update_bulk_avx2(work, range, mask_row, cursor);
        const __m256i zero = _mm256_setzero_si256();
        if (cursor.window + kAvxStride2 <= range.last_exclusive) {
            const int start = cursor.window;
            const int mask_offset = cursor.mask_offset;
            __m256i current0 = _mm256_loadu_si256(reinterpret_cast<const __m256i*>(remaining + start));
            __m256i current1 = _mm256_loadu_si256(reinterpret_cast<const __m256i*>(remaining + start + kAvxLanes));
            current0 = _mm256_sub_epi16(current0, _mm256_loadu_si256(reinterpret_cast<const __m256i*>(mask_row + mask_offset)));
            current1 = _mm256_sub_epi16(current1, _mm256_loadu_si256(reinterpret_cast<const __m256i*>(mask_row + mask_offset + kAvxLanes)));
            _mm256_storeu_si256(reinterpret_cast<__m256i*>(remaining + start), current0);
            _mm256_storeu_si256(reinterpret_cast<__m256i*>(remaining + start + kAvxLanes), current1);
            const __m256i any_ready = _mm256_or_si256(_mm256_cmpeq_epi16(current0, zero), _mm256_cmpeq_epi16(current1, zero));
            if (_mm256_testz_si256(any_ready, any_ready) == 0) {
                enqueue_ready_avx2(work, start, current0);
                enqueue_ready_avx2(work, start + kAvxLanes, current1);
            }
            cursor.window += kAvxStride2;
            cursor.mask_offset += kAvxStride2;
        }
        if (cursor.window + kAvxLanes <= range.last_exclusive) {
            const int start = cursor.window;
            const int mask_offset = cursor.mask_offset;
            __m256i current = _mm256_loadu_si256(reinterpret_cast<const __m256i*>(remaining + start));
            current = _mm256_sub_epi16(current, _mm256_loadu_si256(reinterpret_cast<const __m256i*>(mask_row + mask_offset)));
            _mm256_storeu_si256(reinterpret_cast<__m256i*>(remaining + start), current);
            const __m256i equal_mask = _mm256_cmpeq_epi16(current, zero);
            if (_mm256_testz_si256(equal_mask, equal_mask) == 0) {
                enqueue_ready_avx2(work, start, current);
            }
            cursor.window += kAvxLanes;
            cursor.mask_offset += kAvxLanes;
        }
        if (cursor.window + kSseLanes <= range.last_exclusive) {
            const int start = cursor.window;
            const int mask_offset = cursor.mask_offset;
            const __m128i inc = _mm_loadu_si128(reinterpret_cast<const __m128i*>(mask_row + mask_offset));
            __m128i current = _mm_loadu_si128(reinterpret_cast<const __m128i*>(remaining + start));
            current = _mm_sub_epi16(current, inc);
            _mm_storeu_si128(reinterpret_cast<__m128i*>(remaining + start), current);
            const auto mask = static_cast<unsigned>(_mm_movemask_epi8(_mm_cmpeq_epi16(current, _mm_setzero_si128())));
            if (mask != 0U) {
                for (int lane = 0; lane < kSseLanes; ++lane) {
                    if (((mask >> (static_cast<unsigned>(lane) * kLanePairShift)) & kLanePairMask) != 0U) {
                        enqueue_window(work, start + lane);
                    }
                }
            }
            cursor.window += kSseLanes;
            cursor.mask_offset += kSseLanes;
        }
        for (int window = cursor.window, mask_offset = cursor.mask_offset; window < range.last_exclusive; ++window, ++mask_offset) {
            const auto left = static_cast<std::uint16_t>(remaining[window] - mask_row[mask_offset]);
            if (left == 0) {
                enqueue_window(work, window);
            } else {
                remaining[window] = left;
            }
        }
    }
#endif
};
