#include <algorithm>
#include <array>
#include <bit>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <string>
#include <vector>

// LeetCode 936 single-file submission: AVX2 wave fast path, SSE2/scalar fallbacks and the
// incremental reverse-stamping engine must remain in this file because the judge accepts one source file.
// Reverse stamping peels windows whose still-alive characters match the stamp; the wave fast path clears
// all currently matching windows together and recomputes blocked windows from alive positions with AVX2
// bit shifts, while high-wave inputs fall back to incremental mismatch counts.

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

#if OPT_936_HAS_AVX2_TARGET
constexpr int kPadWords = 16;
constexpr int kWaveRowWords = 36;
constexpr int kWaveLetterCount = 26;
constexpr int kWaveProbeCount = 4;
constexpr int kWaveMinLength = 20;
constexpr int kSlowWaveDivisor = 16;
constexpr int kSlowWaveAbortCount = 3;
constexpr int kAliveGuardDivisor = 8;
constexpr long long kWaveBudgetLengthFactor = 8;
constexpr long long kWaveWorkDivisor = 20;
constexpr int kCandidateDensityDivisor = 4;
constexpr unsigned kAllBytesMask = 0xFFFFFFFFU;
constexpr int kVectorWords = 4;
constexpr std::size_t kWaveRowTableSize = static_cast<std::size_t>(kWaveLetterCount) * static_cast<std::size_t>(kWaveRowWords);

struct ClearSpan {
    int start;
    int end;
};

struct ProbeSpec {
    int offset;
    int count;
    char value;
};

auto wave_clear_range(std::uint64_t* const alive, int& alive_count, const ClearSpan& span) -> void {
    const int first_word = word_index(span.start);
    const int last_word = word_index(span.end - 1);
    if (first_word == last_word) {
        const std::uint64_t lower = kAllOnes << static_cast<unsigned>(word_offset(span.start));
        const int end_bit = word_offset(span.end);
        const std::uint64_t upper = end_bit != 0 ? (std::uint64_t{1} << static_cast<unsigned>(end_bit)) - 1U : kAllOnes;
        const std::uint64_t mask = lower & upper;
        alive_count -= std::popcount(alive[first_word] & mask);
        alive[first_word] &= ~mask;
        return;
    }
    const std::uint64_t first_mask = kAllOnes << static_cast<unsigned>(word_offset(span.start));
    alive_count -= std::popcount(alive[first_word] & first_mask);
    alive[first_word] &= ~first_mask;
    for (int word = first_word + 1; word < last_word; ++word) {
        alive_count -= std::popcount(alive[word]);
        alive[word] = 0;
    }
    const int end_bit = word_offset(span.end);
    const std::uint64_t last_mask = end_bit != 0 ? (std::uint64_t{1} << static_cast<unsigned>(end_bit)) - 1U : kAllOnes;
    alive_count -= std::popcount(alive[last_word] & last_mask);
    alive[last_word] &= ~last_mask;
}

__attribute__((target("avx2"))) auto wave_build_probe_mask(const char* const target_data, const ProbeSpec& spec, std::uint64_t* const mask_data) -> void {
    const int end_position = spec.offset + spec.count;
    const __m256i broadcast = _mm256_set1_epi8(spec.value);
    int window = 0;
    for (; spec.offset + window + kAvxBytes <= end_position; window += kAvxBytes) {
        const __m256i chunk = _mm256_loadu_si256(reinterpret_cast<const __m256i*>(target_data + spec.offset + window));
        const auto bits = static_cast<unsigned>(_mm256_movemask_epi8(_mm256_cmpeq_epi8(chunk, broadcast)));
        const int word = word_index(window);
        mask_data[word] |= static_cast<std::uint64_t>(bits) << static_cast<unsigned>(word_offset(window));
    }
    const int remaining = spec.count - window;
    if (remaining > 0) {
        if (spec.count >= kAvxBytes) {
            const int back_window = spec.count - kAvxBytes;
            const __m256i chunk = _mm256_loadu_si256(reinterpret_cast<const __m256i*>(target_data + spec.offset + back_window));
            const auto raw_bits = static_cast<unsigned>(_mm256_movemask_epi8(_mm256_cmpeq_epi8(chunk, broadcast)));
            const auto bits = raw_bits >> static_cast<unsigned>(kAvxBytes - remaining);
            const int word = word_index(window);
            mask_data[word] |= static_cast<std::uint64_t>(bits) << static_cast<unsigned>(word_offset(window));
        } else {
            for (; window < spec.count; ++window) {
                if (target_data[spec.offset + window] == spec.value) {
                    const int word = word_index(window);
                    mask_data[word] |= std::uint64_t{1} << static_cast<unsigned>(word_offset(window));
                }
            }
        }
    }
}

__attribute__((target("avx2"))) auto wave_verify_window(const char* const stamp_data, const char* const window_data, const int stamp_length) -> bool {
    int offset = 0;
    for (; offset + kAvxBytes <= stamp_length; offset += kAvxBytes) {
        const __m256i stamp_chunk = _mm256_loadu_si256(reinterpret_cast<const __m256i*>(stamp_data + offset));
        const __m256i target_chunk = _mm256_loadu_si256(reinterpret_cast<const __m256i*>(window_data + offset));
        const auto mask = static_cast<unsigned>(_mm256_movemask_epi8(_mm256_cmpeq_epi8(stamp_chunk, target_chunk)));
        if (mask != kAllBytesMask) {
            return false;
        }
    }
    if (stamp_length >= kAvxBytes) {
        if (offset < stamp_length) {
            const int back = stamp_length - kAvxBytes;
            const __m256i stamp_chunk = _mm256_loadu_si256(reinterpret_cast<const __m256i*>(stamp_data + back));
            const __m256i target_chunk = _mm256_loadu_si256(reinterpret_cast<const __m256i*>(window_data + back));
            const auto mask = static_cast<unsigned>(_mm256_movemask_epi8(_mm256_cmpeq_epi8(stamp_chunk, target_chunk)));
            if (mask != kAllBytesMask) {
                return false;
            }
        }
        return true;
    }
    return std::memcmp(stamp_data, window_data, static_cast<std::size_t>(stamp_length)) == 0;
}

// NOLINTNEXTLINE(bugprone-easily-swappable-parameters): pattern and text lengths are positional and have a single internal call site
auto wave_kmp_matches(const char* const stamp_data, const char* const target_data, const int stamp_length, const int target_length, std::uint16_t* const match_data) -> int {
    std::array<int, kMaxLength + 2> prefix{};
    auto* const prefix_data = prefix.data();
    prefix_data[0] = 0;
    for (int i = 1; i < stamp_length; ++i) {
        int matched = prefix_data[i - 1];
        while (matched > 0 && stamp_data[i] != stamp_data[matched]) {
            matched = prefix_data[matched - 1];
        }
        if (stamp_data[i] == stamp_data[matched]) {
            ++matched;
        }
        prefix_data[i] = matched;
    }
    int match_count = 0;
    int matched = 0;
    for (int i = 0; i < target_length; ++i) {
        while (matched > 0 && target_data[i] != stamp_data[matched]) {
            matched = prefix_data[matched - 1];
        }
        if (target_data[i] == stamp_data[matched]) {
            ++matched;
        }
        if (matched == stamp_length) {
            match_data[match_count++] = static_cast<std::uint16_t>(i - stamp_length + 1);
            matched = prefix_data[matched - 1];
        }
    }
    return match_count;
}

auto wave_collect_probes(const int stamp_length, std::array<int, kWaveProbeCount>& probes) -> int {
    auto* const probe_data = probes.data();
    int probe_count = 0;
    const auto add_probe = [probe_data, &probe_count](const int offset) -> void {
        for (int i = 0; i < probe_count; ++i) {
            if (probe_data[i] == offset) {
                return;
            }
        }
        probe_data[probe_count++] = offset;
    };
    add_probe(0);
    if (stamp_length >= 2) {
        add_probe(stamp_length - 1);
    }
    if (stamp_length >= 3) {
        add_probe(1);
    }
    if (stamp_length >= 4) {
        add_probe(stamp_length / 2);
    }
    return probe_count;
}

__attribute__((target("avx2"))) auto wave_find_initial_matches(const std::string& stamp, const std::string& target, const int stamp_length, std::uint16_t* const match_data) -> int {
    const char* const stamp_data = stamp.data();
    const char* const target_data = target.data();
    const int target_length = static_cast<int>(target.size());
    const int window_count = target_length - stamp_length + 1;
    std::array<int, kWaveProbeCount> probes{};
    const int probe_count = wave_collect_probes(stamp_length, probes);
    std::array<std::uint64_t, kMaxWords> candidates{};
    auto* const candidates_data = candidates.data();
    const int candidate_word_count = word_index(window_count + static_cast<int>(kWordMask));
    for (int word = 0; word < candidate_word_count; ++word) {
        candidates_data[word] = kAllOnes;
    }
    const int window_tail = word_offset(window_count);
    if (window_tail != 0) {
        candidates_data[word_index(window_count - 1)] &= (std::uint64_t{1} << static_cast<unsigned>(window_tail)) - 1U;
    }
    const auto* const probe_data = probes.data();
    for (int i = 0; i < probe_count; ++i) {
        std::array<std::uint64_t, kMaxWords> probe_mask{};
        auto* const probe_mask_data = probe_mask.data();
        const ProbeSpec spec{.offset = probe_data[i], .count = window_count, .value = stamp_data[probe_data[i]]};
        wave_build_probe_mask(target_data, spec, probe_mask_data);
        for (int word = 0; word < candidate_word_count; ++word) {
            candidates_data[word] &= probe_mask_data[word];
        }
    }
    const bool probes_cover_all = probe_count == stamp_length;
    if (!probes_cover_all) {
        int candidate_total = 0;
        for (int word = 0; word < candidate_word_count; ++word) {
            candidate_total += std::popcount(candidates_data[word]);
        }
        if (candidate_total > window_count / kCandidateDensityDivisor) {
            return wave_kmp_matches(stamp_data, target_data, stamp_length, target_length, match_data);
        }
    }
    int match_count = 0;
    for (int word = 0; word < candidate_word_count; ++word) {
        std::uint64_t bits = candidates_data[word];
        while (bits != 0) {
            const int bit = std::countr_zero(bits);
            bits &= bits - 1;
            const int start = (word * kWordBits) + bit;
            if (probes_cover_all || wave_verify_window(stamp_data, target_data + start, stamp_length)) {
                match_data[match_count++] = static_cast<std::uint16_t>(start);
            }
        }
    }
    return match_count;
}

template <int VecCount>
__attribute__((target("avx2"))) auto wave_accumulate_live(const std::uint64_t* const source_rows, const char* const target_data, const int stamp_length, const std::uint64_t* const alive, const int alive_words, const std::uint64_t* const valid_words, std::uint64_t* const blocked) -> void {
    std::array<__m256i, VecCount> mask_vectors{};
    std::array<__m256i, VecCount> accumulators{};
    auto* const mask_data = mask_vectors.data();
    auto* const acc_data = accumulators.data();
    for (int vec_index = 0; vec_index < VecCount; ++vec_index) {
        const auto word_shift = static_cast<std::ptrdiff_t>(vec_index) * kVectorWords;
        mask_data[vec_index] = _mm256_loadu_si256(reinterpret_cast<const __m256i*>(valid_words + word_shift));
        acc_data[vec_index] = _mm256_setzero_si256();
    }
    for (int aword = 0; aword < alive_words; ++aword) {
        std::uint64_t bits = alive[aword];
        while (bits != 0) {
            const int bit = std::countr_zero(bits);
            bits &= bits - 1;
            const int index = (aword * kWordBits) + bit;
            const int letter = static_cast<unsigned char>(target_data[index]) - 'a';
            const int safe_letter = (letter >= 0 && letter < kWaveLetterCount) ? letter : 0;
            const auto row_offset = static_cast<std::ptrdiff_t>(safe_letter) * kWaveRowWords;
            const std::uint64_t* const source_base = source_rows + row_offset;
            const int base_bit = (stamp_length - 1 - index) + (kPadWords * kWordBits);
            const std::uint64_t* const source = source_base + word_index(base_bit);
            const int offset = word_offset(base_bit);
            const __m256i right_count = _mm256_set1_epi64x(static_cast<long long>(offset));
            const __m256i left_count = _mm256_set1_epi64x(static_cast<long long>(kWordBits - offset));
            for (int vec_index = 0; vec_index < VecCount; ++vec_index) {
                const auto word_shift = static_cast<std::ptrdiff_t>(vec_index) * kVectorWords;
                const __m256i low = _mm256_loadu_si256(reinterpret_cast<const __m256i*>(source + word_shift));
                const __m256i high = _mm256_loadu_si256(reinterpret_cast<const __m256i*>(source + word_shift + 1));
                const __m256i value = _mm256_and_si256(_mm256_or_si256(_mm256_srlv_epi64(low, right_count), _mm256_sllv_epi64(high, left_count)), mask_data[vec_index]);
                acc_data[vec_index] = _mm256_or_si256(acc_data[vec_index], value);
            }
        }
    }
    for (int vec_index = 0; vec_index < VecCount; ++vec_index) {
        const auto word_shift = static_cast<std::ptrdiff_t>(vec_index) * kVectorWords;
        _mm256_storeu_si256(reinterpret_cast<__m256i*>(blocked + word_shift), acc_data[vec_index]);
    }
}

auto wave_build_mismatch_rows(const std::string& stamp, const int stamp_length, std::uint64_t* const row_table) -> void {
    const int stamp_words = word_index(stamp_length + static_cast<int>(kWordMask));
    for (int letter = 0; letter < kWaveLetterCount; ++letter) {
        const auto row_offset = (static_cast<std::ptrdiff_t>(letter) * kWaveRowWords) + kPadWords;
        std::fill_n(row_table + row_offset, stamp_words, kAllOnes);
    }
    const int stamp_tail = word_offset(stamp_length);
    if (stamp_tail != 0) {
        const std::uint64_t tail_mask = (std::uint64_t{1} << static_cast<unsigned>(stamp_tail)) - 1U;
        for (int letter = 0; letter < kWaveLetterCount; ++letter) {
            const auto index = ((static_cast<std::ptrdiff_t>(letter) * kWaveRowWords) + kPadWords + stamp_words) - 1;
            row_table[index] &= tail_mask;
        }
    }
    const char* const stamp_data = stamp.data();
    for (int position = 0; position < stamp_length; ++position) {
        const char stamp_char = stamp_data[stamp_length - 1 - position];
        const int letter = static_cast<unsigned char>(stamp_char) - 'a';
        if (letter >= 0 && letter < kWaveLetterCount) {
            const auto index = (static_cast<std::ptrdiff_t>(letter) * kWaveRowWords) + kPadWords + word_index(position);
            row_table[index] &= ~(std::uint64_t{1} << static_cast<unsigned>(word_offset(position)));
        }
    }
}

// NOLINTNEXTLINE(bugprone-easily-swappable-parameters): window and word counts are always passed from wave_sweep in fixed order
auto wave_prepare_valid_words(const int window_count, const int out_words, std::uint64_t* const valid_words) -> void {
    for (int word = 0; word < out_words; ++word) {
        valid_words[word] = kAllOnes;
    }
    const int window_tail = word_offset(window_count);
    if (window_tail != 0) {
        valid_words[out_words - 1] &= (std::uint64_t{1} << static_cast<unsigned>(window_tail)) - 1U;
    }
}

// NOLINTNEXTLINE(bugprone-easily-swappable-parameters): window count and word count are internal positional dimensions fixed by the caller
auto wave_collect_ready(const std::uint64_t* const blocked, const std::uint64_t* const removed, const int window_count, const int out_words, std::uint64_t* const ready) -> bool {
    bool any_ready = false;
    const int window_tail = word_offset(window_count);
    for (int word = 0; word < out_words; ++word) {
        std::uint64_t valid = kAllOnes;
        if (word == out_words - 1 && window_tail != 0) {
            valid = (std::uint64_t{1} << static_cast<unsigned>(window_tail)) - 1U;
        }
        const std::uint64_t value = (~blocked[word]) & valid & ~removed[word];
        ready[word] = value;
        if (value != 0) {
            any_ready = true;
        }
    }
    return any_ready;
}

// NOLINTNEXTLINE(bugprone-easily-swappable-parameters): bit word count and stamp length are distinct positional dimensions fixed by the caller
auto wave_apply_ready(const std::uint64_t* const ready, const int out_words, const int stamp_length, std::uint64_t* const removed, std::vector<int>& order, std::uint64_t* const alive, int& alive_count) -> void {
    int wave_first = -1;
    int wave_end = 0;
    for (int word = 0; word < out_words; ++word) {
        std::uint64_t bits = ready[word];
        while (bits != 0) {
            const int bit = std::countr_zero(bits);
            bits &= bits - 1;
            const int window = (word * kWordBits) + bit;
            removed[word] |= std::uint64_t{1} << static_cast<unsigned>(bit);
            order.push_back(window);
            if (wave_first < 0) {
                wave_first = window;
                wave_end = window + stamp_length;
            } else if (window <= wave_end) {
                wave_end = window + stamp_length;
            } else {
                wave_clear_range(alive, alive_count, ClearSpan{.start = wave_first, .end = wave_end});
                wave_first = window;
                wave_end = window + stamp_length;
            }
        }
    }
    if (wave_first >= 0) {
        wave_clear_range(alive, alive_count, ClearSpan{.start = wave_first, .end = wave_end});
    }
}

// NOLINTNEXTLINE(bugprone-easily-swappable-parameters): match count and stamp length are positional; removed and alive bitsets are distinct role buffers
auto wave_apply_initial_matches(const std::uint16_t* const match_data, const int match_count, const int stamp_length, std::vector<int>& order, std::uint64_t* const removed, std::uint64_t* const alive, int& alive_count) -> void {
    for (int i = 0; i < match_count; ++i) {
        const int start = match_data[i];
        order.push_back(start);
        removed[word_index(start)] |= std::uint64_t{1} << static_cast<unsigned>(word_offset(start));
    }
    int merge_start = match_data[0];
    int merge_end = merge_start + stamp_length;
    for (int i = 1; i < match_count; ++i) {
        const int start = match_data[i];
        if (start <= merge_end) {
            merge_end = start + stamp_length;
        } else {
            wave_clear_range(alive, alive_count, ClearSpan{.start = merge_start, .end = merge_end});
            merge_start = start;
            merge_end = start + stamp_length;
        }
    }
    wave_clear_range(alive, alive_count, ClearSpan{.start = merge_start, .end = merge_end});
}

auto wave_accumulate_dispatch(const int vec_count, const std::uint64_t* const source_rows, const char* const target_data, const int stamp_length, const std::uint64_t* const alive, const int alive_words, const std::uint64_t* const valid_words, std::uint64_t* const blocked) -> void {
    if (vec_count == 1) {
        wave_accumulate_live<1>(source_rows, target_data, stamp_length, alive, alive_words, valid_words, blocked);
    } else if (vec_count == 2) {
        wave_accumulate_live<2>(source_rows, target_data, stamp_length, alive, alive_words, valid_words, blocked);
    } else if (vec_count == 3) {
        wave_accumulate_live<3>(source_rows, target_data, stamp_length, alive, alive_words, valid_words, blocked);
    } else {
        wave_accumulate_live<4>(source_rows, target_data, stamp_length, alive, alive_words, valid_words, blocked);
    }
}

auto wave_sweep(const std::string& stamp, const std::string& target, const int stamp_length, const int target_length, const int window_count, std::vector<int>& order) -> int {
    const int out_words = word_index(window_count + static_cast<int>(kWordMask));
    const int stride = ((out_words + kVectorWords - 1) / kVectorWords) * kVectorWords;
    const int alive_words = word_index(target_length + static_cast<int>(kWordMask));
    const int vec_count = stride / kVectorWords;
    std::array<std::uint16_t, kMaxLength + 2> matches{};
    const int match_count = wave_find_initial_matches(stamp, target, stamp_length, matches.data());
    if (match_count == 0) {
        return 0;
    }
    order.reserve(static_cast<std::size_t>(window_count));
    std::array<std::uint64_t, kMaxWords> alive{};
    auto* const alive_data = alive.data();
    for (int word = 0; word < alive_words; ++word) {
        alive_data[word] = kAllOnes;
    }
    const int alive_tail = word_offset(target_length);
    if (alive_tail != 0) {
        alive_data[alive_words - 1] &= (std::uint64_t{1} << static_cast<unsigned>(alive_tail)) - 1U;
    }
    int alive_count = target_length;
    std::array<std::uint64_t, kMaxWords> removed{};
    auto* const removed_data = removed.data();
    wave_apply_initial_matches(matches.data(), match_count, stamp_length, order, removed_data, alive_data, alive_count);
    if (alive_count == 0) {
        std::ranges::reverse(order);
        return 1;
    }
    const long long wave_budget_units = (kWaveBudgetLengthFactor * static_cast<long long>(target_length))
        + ((static_cast<long long>(window_count) * static_cast<long long>(stamp_length)) / kWaveWorkDivisor);
    if (alive_count > target_length / kAliveGuardDivisor && static_cast<long long>(alive_count) * vec_count > wave_budget_units) {
        return -1;
    }
    std::array<std::uint64_t, kWaveRowTableSize> mismatch_bits{};
    auto* const row_table = mismatch_bits.data();
    wave_build_mismatch_rows(stamp, stamp_length, row_table);
    const char* const target_data = target.data();
    std::array<std::uint64_t, kMaxWords> valid_words{};
    auto* const valid_data = valid_words.data();
    wave_prepare_valid_words(window_count, out_words, valid_data);
    std::array<std::uint64_t, kMaxWords> blocked{};
    auto* const blocked_data = blocked.data();
    long long wave_work_units = 0;
    const int slow_limit = std::max(2, stamp_length / kSlowWaveDivisor);
    int slow_waves = 0;
    while (alive_count > 0) {
        wave_work_units += static_cast<long long>(alive_count) * vec_count;
        if (wave_work_units > wave_budget_units && alive_count > target_length / kAliveGuardDivisor) {
            return -1;
        }
        const int alive_before = alive_count;
        std::fill_n(blocked_data, stride, std::uint64_t{0});
        wave_accumulate_dispatch(vec_count, row_table, target_data, stamp_length, alive_data, alive_words, valid_data, blocked_data);
        std::array<std::uint64_t, kMaxWords> ready{};
        auto* const ready_data = ready.data();
        if (!wave_collect_ready(blocked_data, removed_data, window_count, out_words, ready_data)) {
            return 0;
        }
        wave_apply_ready(ready_data, out_words, stamp_length, removed_data, order, alive_data, alive_count);
        const int cleared_now = alive_before - alive_count;
        if (cleared_now < slow_limit && alive_count > target_length / kAliveGuardDivisor) {
            ++slow_waves;
            if (slow_waves >= kSlowWaveAbortCount) {
                return -1;
            }
        } else {
            slow_waves = 0;
        }
    }
    std::ranges::reverse(order);
    return 1;
}
#endif

}  // namespace

class Solution {
public:
    auto movesToStamp(std::string stamp, std::string target) -> std::vector<int> {  // NOLINT(readability-convert-member-functions-to-static,performance-unnecessary-value-param): LeetCode template requires non-static member with by-value parameters
        const std::size_t stamp_size = stamp.size();
        const std::size_t target_size = target.size();
        if (stamp_size == 0 || target_size < stamp_size || target_size > static_cast<std::size_t>(kMaxLength)) {
            return {};
        }
        const int stamp_length = static_cast<int>(stamp_size);
        const int target_length = static_cast<int>(target_size);
        const int window_count = target_length - stamp_length + 1;
#if OPT_936_HAS_AVX2_TARGET
        const bool avx2_available = cpu_has_avx2_cached();
        if (avx2_available && target_length >= kWaveMinLength) {
            std::vector<int> wave_order;
            const int wave_status = wave_sweep(stamp, target, stamp_length, target_length, window_count, wave_order);
            if (wave_status == 1) {
                return wave_order;
            }
            if (wave_status == 0) {
                return {};
            }
        }
#endif

        Workspace work;
        work.target = &target;
        work.stamp_length = stamp_length;
        work.target_length = target_length;
        work.window_count = window_count;
        auto* const rev_stamp = work.rev_stamp.data();
        for (int offset = 0; offset < stamp_length; ++offset) {
            rev_stamp[offset] = stamp[static_cast<std::size_t>(stamp_length - 1 - offset)];
        }
        std::fill_n(work.mask_built.data(), kLetterSlots, std::uint8_t{0});
#if OPT_936_HAS_AVX2_TARGET
        work.use_avx2 = avx2_available;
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
