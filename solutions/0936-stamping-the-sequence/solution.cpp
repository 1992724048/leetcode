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

#ifdef _MSC_VER
#define OPT_936_NOINLINE __declspec(noinline)  // NOLINT(cppcoreguidelines-macro-usage): cross-compiler noinline attribute selection
#else
#define OPT_936_NOINLINE [[gnu::noinline]]  // NOLINT(cppcoreguidelines-macro-usage): cross-compiler noinline attribute selection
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
constexpr int kProbeStopDivisor = 64;
constexpr int kWaveLetterCount = 26;
constexpr int kWaveProbeCount = 4;
constexpr int kWaveMinLength = 20;
constexpr int kSlowWaveDivisor = 16;
constexpr int kSlowWaveAbortCount = 3;
constexpr int kAliveGuardDivisor = 3;
constexpr long long kWaveBudgetLengthFactor = 8;
constexpr long long kWaveWorkDivisor = 20;
constexpr int kCandidateDensityDivisor = 4;
constexpr unsigned kAllBytesMask = 0xFFFFFFFFU;
constexpr int kVectorWords = 4;
constexpr int kWaveMaxStrideWords = 16;
constexpr std::size_t kWaveRowTableSize = static_cast<std::size_t>(kWaveLetterCount + 1) * static_cast<std::size_t>(kWaveRowWords);
constexpr std::size_t kWaveTableWords = static_cast<std::size_t>(kMaxLength) * static_cast<std::size_t>(kWaveMaxStrideWords);

struct ClearSpan {
    int start;
    int end;
};

struct ProbeSpec {
    int offset;
    int count;
    char value;
};

auto wave_clear_range(std::uint64_t* const alive, const ClearSpan& span) -> void {
    const int first_word = word_index(span.start);
    const int last_word = word_index(span.end - 1);
    if (first_word == last_word) {
        const std::uint64_t lower = kAllOnes << static_cast<unsigned>(word_offset(span.start));
        const int end_bit = word_offset(span.end);
        const std::uint64_t upper = end_bit != 0 ? (std::uint64_t{1} << static_cast<unsigned>(end_bit)) - 1U : kAllOnes;
        alive[first_word] &= ~(lower & upper);
        return;
    }
    const std::uint64_t first_mask = kAllOnes << static_cast<unsigned>(word_offset(span.start));
    alive[first_word] &= ~first_mask;
    const int middle_count = last_word - first_word - 1;
    if (middle_count >= kVectorWords) {
        std::memset(alive + first_word + 1, 0, static_cast<std::size_t>(middle_count) * sizeof(std::uint64_t));
    } else {
        for (int word = first_word + 1; word < last_word; ++word) {
            alive[word] = 0;
        }
    }
    const int end_bit = word_offset(span.end);
    const std::uint64_t last_mask = end_bit != 0 ? (std::uint64_t{1} << static_cast<unsigned>(end_bit)) - 1U : kAllOnes;
    alive[last_word] &= ~last_mask;
}

__attribute__((target("avx2"))) auto wave_count_alive(const std::uint64_t* const alive, const int alive_words) -> int {
    if (alive_words < kVectorWords) {
        int count = 0;
        for (int word = 0; word < alive_words; ++word) {
            count += std::popcount(alive[word]);
        }
        return count;
    }
    const __m256i lookup = _mm256_setr_epi8(
        0, 1, 1, 2, 1, 2, 2, 3, 1, 2, 2, 3, 2, 3, 3, 4,
        0, 1, 1, 2, 1, 2, 2, 3, 1, 2, 2, 3, 2, 3, 3, 4);
    const __m256i low_mask = _mm256_set1_epi8(0x0F);
    const __m256i zero = _mm256_setzero_si256();
    __m256i total = zero;
    const int vector_words = (alive_words / kVectorWords) * kVectorWords;
    for (int word = 0; word < vector_words; word += kVectorWords) {
        const __m256i value = _mm256_loadu_si256(reinterpret_cast<const __m256i*>(alive + word));
        const __m256i low = _mm256_and_si256(value, low_mask);
        const __m256i high = _mm256_and_si256(_mm256_srli_epi16(value, 4), low_mask);
        const __m256i counts = _mm256_add_epi8(_mm256_shuffle_epi8(lookup, low), _mm256_shuffle_epi8(lookup, high));
        total = _mm256_add_epi64(total, _mm256_sad_epu8(counts, zero));
    }
    alignas(kAvxBytes) std::array<std::uint64_t, kVectorWords> lanes{};
    _mm256_store_si256(reinterpret_cast<__m256i*>(lanes.data()), total);
    const auto* const lane_data = lanes.data();
    int count = static_cast<int>(lane_data[0] + lane_data[1] + lane_data[2] + lane_data[3]);
    for (int word = vector_words; word < alive_words; ++word) {
        count += std::popcount(alive[word]);
    }
    return count;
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

__attribute__((target("avx2"))) auto wave_filter_candidates(std::uint64_t* const candidates_data, const int candidate_word_count, const std::uint64_t* const probe_mask_data) -> int {
    int total = 0;
    for (int word = 0; word < candidate_word_count; ++word) {
        candidates_data[word] &= probe_mask_data[word];
        total += std::popcount(candidates_data[word]);
    }
    return total;
}

auto wave_sole_candidate(const std::uint64_t* const candidates_data, const int candidate_word_count) -> int {
    for (int word = 0; word < candidate_word_count; ++word) {
        if (candidates_data[word] != 0) {
            return (word * kWordBits) + std::countr_zero(candidates_data[word]);
        }
    }
    return 0;
}

// NOLINTNEXTLINE(bugprone-easily-swappable-parameters): stamp length and candidate word count are distinct positional dimensions fixed by the single internal caller
__attribute__((target("avx2"))) auto wave_collect_candidates(const char* const stamp_data, const char* const target_data, const int stamp_length, const int candidate_word_count, const std::uint64_t* const candidates_data, const bool probes_cover_all, std::uint16_t* const match_data) -> int {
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
    const int stop_limit = std::max(1, window_count / kProbeStopDivisor);
    int candidate_total = 0;
    bool all_probes_applied = true;
    for (int i = 0; i < probe_count; ++i) {
        std::array<std::uint64_t, kMaxWords> probe_mask{};
        auto* const probe_mask_data = probe_mask.data();
        const ProbeSpec spec{.offset = probe_data[i], .count = window_count, .value = stamp_data[probe_data[i]]};
        wave_build_probe_mask(target_data, spec, probe_mask_data);
        candidate_total = wave_filter_candidates(candidates_data, candidate_word_count, probe_mask_data);
        if (candidate_total == 0) {
            return 0;
        }
        if (candidate_total == 1) {
            const int sole_start = wave_sole_candidate(candidates_data, candidate_word_count);
            if (wave_verify_window(stamp_data, target_data + sole_start, stamp_length)) {
                match_data[0] = static_cast<std::uint16_t>(sole_start);
                return 1;
            }
            return 0;
        }
        if (i + 1 < probe_count && candidate_total <= stop_limit) {
            all_probes_applied = false;
            break;
        }
    }
    const bool probes_cover_all = all_probes_applied && probe_count == stamp_length;
    if (all_probes_applied && !probes_cover_all && candidate_total > window_count / kCandidateDensityDivisor) {
        return wave_kmp_matches(stamp_data, target_data, stamp_length, target_length, match_data);
    }
    return wave_collect_candidates(stamp_data, target_data, stamp_length, candidate_word_count, candidates_data, probes_cover_all, match_data);
}

template <int VecCount>
// NOLINTNEXTLINE(bugprone-easily-swappable-parameters): blocked and table are distinct output buffers (current wave result vs cached per-index rows)
__attribute__((target("avx2"))) auto wave_accumulate_store(const std::uint64_t* const source_rows, const int* const letter_slots, const char* const target_data, const int stamp_length, const std::uint64_t* const alive, const int alive_words, const std::uint64_t* const valid_words, std::uint64_t* const blocked, std::uint64_t* const table, const int stride) -> void {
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
            const int row_slot = (letter >= 0 && letter < kWaveLetterCount) ? letter_slots[letter] : 0;
            const auto row_offset = static_cast<std::ptrdiff_t>(row_slot) * kWaveRowWords;
            const std::uint64_t* const source_base = source_rows + row_offset;
            const int base_bit = (stamp_length - 1 - index) + (kPadWords * kWordBits);
            const std::uint64_t* const source = source_base + word_index(base_bit);
            const int offset = word_offset(base_bit);
            const __m256i right_count = _mm256_set1_epi64x(static_cast<long long>(offset));
            const __m256i left_count = _mm256_set1_epi64x(static_cast<long long>(kWordBits - offset));
            std::uint64_t* const table_row = table + (static_cast<std::ptrdiff_t>(index) * stride);
            for (int vec_index = 0; vec_index < VecCount; ++vec_index) {
                const auto word_shift = static_cast<std::ptrdiff_t>(vec_index) * kVectorWords;
                const __m256i low = _mm256_loadu_si256(reinterpret_cast<const __m256i*>(source + word_shift));
                const __m256i high = _mm256_loadu_si256(reinterpret_cast<const __m256i*>(source + word_shift + 1));
                const __m256i value = _mm256_and_si256(_mm256_or_si256(_mm256_srlv_epi64(low, right_count), _mm256_sllv_epi64(high, left_count)), mask_data[vec_index]);
                _mm256_storeu_si256(reinterpret_cast<__m256i*>(table_row + word_shift), value);
                acc_data[vec_index] = _mm256_or_si256(acc_data[vec_index], value);
            }
        }
    }
    for (int vec_index = 0; vec_index < VecCount; ++vec_index) {
        const auto word_shift = static_cast<std::ptrdiff_t>(vec_index) * kVectorWords;
        _mm256_storeu_si256(reinterpret_cast<__m256i*>(blocked + word_shift), acc_data[vec_index]);
    }
}

template <int VecCount>
__attribute__((target("avx2"))) auto wave_accumulate_table(const std::uint64_t* const table, const int stride, const std::uint64_t* const alive, const int alive_words, std::uint64_t* const blocked) -> void {
    std::array<__m256i, VecCount> accumulators{};
    auto* const acc_data = accumulators.data();
    for (int vec_index = 0; vec_index < VecCount; ++vec_index) {
        acc_data[vec_index] = _mm256_setzero_si256();
    }
    for (int aword = 0; aword < alive_words; ++aword) {
        std::uint64_t bits = alive[aword];
        while (bits != 0) {
            const int bit = std::countr_zero(bits);
            bits &= bits - 1;
            const int index = (aword * kWordBits) + bit;
            const std::uint64_t* const row = table + (static_cast<std::ptrdiff_t>(index) * stride);
            for (int vec_index = 0; vec_index < VecCount; ++vec_index) {
                const auto word_shift = static_cast<std::ptrdiff_t>(vec_index) * kVectorWords;
                const __m256i value = _mm256_loadu_si256(reinterpret_cast<const __m256i*>(row + word_shift));
                acc_data[vec_index] = _mm256_or_si256(acc_data[vec_index], value);
            }
        }
    }
    for (int vec_index = 0; vec_index < VecCount; ++vec_index) {
        const auto word_shift = static_cast<std::ptrdiff_t>(vec_index) * kVectorWords;
        _mm256_storeu_si256(reinterpret_cast<__m256i*>(blocked + word_shift), acc_data[vec_index]);
    }
}

__attribute__((target("avx2"))) auto wave_build_mismatch_rows(const std::string& stamp, const int stamp_length, std::uint64_t* const row_table, int* const letter_slots) -> bool {
    const int stamp_words = word_index(stamp_length + static_cast<int>(kWordMask));
    auto* const base_data = row_table;
    std::fill_n(base_data, kWaveRowWords, std::uint64_t{0});
    std::fill_n(base_data + kPadWords, stamp_words, kAllOnes);
    const int stamp_tail = word_offset(stamp_length);
    if (stamp_tail != 0) {
        base_data[kPadWords + stamp_words - 1] &= (std::uint64_t{1} << static_cast<unsigned>(stamp_tail)) - 1U;
    }
    for (int letter = 0; letter < kWaveLetterCount; ++letter) {
        letter_slots[letter] = 0;
    }
    const char* const stamp_data = stamp.data();
    std::uint32_t present_mask = 0U;
    for (int position = 0; position < stamp_length; ++position) {
        const int letter = static_cast<unsigned char>(stamp_data[position]) - 'a';
        if (letter >= 0 && letter < kWaveLetterCount) {
            present_mask |= 1U << static_cast<unsigned>(letter);
        }
    }
    int next_slot = 1;
    for (int letter = 0; letter < kWaveLetterCount; ++letter) {
        if ((present_mask & (1U << static_cast<unsigned>(letter))) != 0U) {
            letter_slots[letter] = next_slot;
            std::memcpy(row_table + (static_cast<std::ptrdiff_t>(next_slot) * kWaveRowWords), base_data, static_cast<std::size_t>(kWaveRowWords) * sizeof(std::uint64_t));
            ++next_slot;
        }
    }
    if (present_mask == 0U) {
        return false;
    }
    alignas(kAvxBytes) std::array<char, kMaxLength + kWordBits> rev_buffer;  // NOLINT(cppcoreguidelines-pro-type-member-init): every byte in the padded range read by the vector compares is written below
    auto* const rev_data = rev_buffer.data();
    const __m256i reverse_mask = _mm256_setr_epi8(
        15, 14, 13, 12, 11, 10, 9, 8, 7, 6, 5, 4, 3, 2, 1, 0,
        15, 14, 13, 12, 11, 10, 9, 8, 7, 6, 5, 4, 3, 2, 1, 0);
    const int full_chunks = stamp_length / kAvxBytes;
    for (int chunk = 0; chunk < full_chunks; ++chunk) {
        const int base = stamp_length - ((chunk + 1) * kAvxBytes);
        const __m256i raw = _mm256_loadu_si256(reinterpret_cast<const __m256i*>(stamp_data + base));
        const __m256i shuffled = _mm256_shuffle_epi8(raw, reverse_mask);
        const __m256i reversed = _mm256_permute2x128_si256(shuffled, shuffled, 0x01);
        _mm256_storeu_si256(reinterpret_cast<__m256i*>(rev_data + (static_cast<std::ptrdiff_t>(chunk) * kAvxBytes)), reversed);
    }
    const int tail_start = full_chunks * kAvxBytes;
    const int tail_count = stamp_length - tail_start;
    for (int offset = 0; offset < tail_count; ++offset) {
        rev_data[tail_start + offset] = stamp_data[tail_count - 1 - offset];
    }
    const int padded_length = stamp_words * kWordBits;
    for (int position = stamp_length; position < padded_length; ++position) {
        rev_data[position] = 0;
    }
    for (int letter = 0; letter < kWaveLetterCount; ++letter) {
        if ((present_mask & (1U << static_cast<unsigned>(letter))) == 0U) {
            continue;
        }
        std::uint64_t* const row_words = row_table + (static_cast<std::ptrdiff_t>(letter_slots[letter]) * kWaveRowWords) + kPadWords;
        const __m256i broadcast = _mm256_set1_epi8(static_cast<char>('a' + letter));
        for (int word = 0; word < stamp_words; ++word) {
            const auto byte_offset = static_cast<std::ptrdiff_t>(word) * kWordBits;
            const __m256i low_chunk = _mm256_loadu_si256(reinterpret_cast<const __m256i*>(rev_data + byte_offset));
            const __m256i high_chunk = _mm256_loadu_si256(reinterpret_cast<const __m256i*>(rev_data + byte_offset + kAvxBytes));
            const auto low_bits = static_cast<std::uint32_t>(_mm256_movemask_epi8(_mm256_cmpeq_epi8(low_chunk, broadcast)));
            const auto high_bits = static_cast<std::uint32_t>(_mm256_movemask_epi8(_mm256_cmpeq_epi8(high_chunk, broadcast)));
            const std::uint64_t equal_bits = static_cast<std::uint64_t>(low_bits) | (static_cast<std::uint64_t>(high_bits) << static_cast<unsigned>(kAvxBytes));
            row_words[word] &= ~equal_bits;
        }
    }
    return true;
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
auto wave_apply_ready_masks(const std::uint64_t* const blocked, std::uint64_t* const removed, const int out_words, const int stamp_length, const std::uint64_t* const valid_words, int* const order_data, int& order_size, std::uint64_t* const alive) -> bool {
    bool any_ready = false;
    int wave_first = -1;
    int wave_end = 0;
    for (int word = 0; word < out_words; ++word) {
        std::uint64_t bits = (~blocked[word]) & valid_words[word] & ~removed[word];
        if (bits != 0) {
            any_ready = true;
            removed[word] |= bits;
            while (bits != 0) {
                const int bit = std::countr_zero(bits);
                bits &= bits - 1;
                const int window = (word * kWordBits) + bit;
                order_data[order_size++] = window;
                if (wave_first < 0) {
                    wave_first = window;
                    wave_end = window + stamp_length;
                } else if (window <= wave_end) {
                    wave_end = window + stamp_length;
                } else {
                    wave_clear_range(alive, ClearSpan{.start = wave_first, .end = wave_end});
                    wave_first = window;
                    wave_end = window + stamp_length;
                }
            }
        }
    }
    if (wave_first >= 0) {
        wave_clear_range(alive, ClearSpan{.start = wave_first, .end = wave_end});
    }
    return any_ready;
}

// NOLINTNEXTLINE(bugprone-easily-swappable-parameters): match count and stamp length are positional; removed and alive bitsets are distinct role buffers
auto wave_apply_initial_matches(const std::uint16_t* const match_data, const int match_count, const int stamp_length, int* const order_data, int& order_size, std::uint64_t* const removed, std::uint64_t* const alive) -> void {
    for (int i = 0; i < match_count; ++i) {
        const int start = match_data[i];
        order_data[order_size++] = start;
        removed[word_index(start)] |= std::uint64_t{1} << static_cast<unsigned>(word_offset(start));
    }
    int merge_start = match_data[0];
    int merge_end = merge_start + stamp_length;
    for (int i = 1; i < match_count; ++i) {
        const int start = match_data[i];
        if (start <= merge_end) {
            merge_end = start + stamp_length;
        } else {
            wave_clear_range(alive, ClearSpan{.start = merge_start, .end = merge_end});
            merge_start = start;
            merge_end = start + stamp_length;
        }
    }
    wave_clear_range(alive, ClearSpan{.start = merge_start, .end = merge_end});
}

auto wave_accumulate_dispatch(const int vec_count, const std::uint64_t* const source_rows, const int* const letter_slots, const char* const target_data, const int stamp_length, const std::uint64_t* const alive, const int alive_words, const std::uint64_t* const valid_words, std::uint64_t* const blocked, std::uint64_t* const table, const int stride) -> void {
    if (vec_count == 1) {
        wave_accumulate_store<1>(source_rows, letter_slots, target_data, stamp_length, alive, alive_words, valid_words, blocked, table, stride);
    } else if (vec_count == 2) {
        wave_accumulate_store<2>(source_rows, letter_slots, target_data, stamp_length, alive, alive_words, valid_words, blocked, table, stride);
    } else if (vec_count == 3) {
        wave_accumulate_store<3>(source_rows, letter_slots, target_data, stamp_length, alive, alive_words, valid_words, blocked, table, stride);
    } else {
        wave_accumulate_store<4>(source_rows, letter_slots, target_data, stamp_length, alive, alive_words, valid_words, blocked, table, stride);
    }
}

auto wave_accumulate_table_dispatch(const int vec_count, const std::uint64_t* const table, const int stride, const std::uint64_t* const alive, const int alive_words, std::uint64_t* const blocked) -> void {
    if (vec_count == 1) {
        wave_accumulate_table<1>(table, stride, alive, alive_words, blocked);
    } else if (vec_count == 2) {
        wave_accumulate_table<2>(table, stride, alive, alive_words, blocked);
    } else if (vec_count == 3) {
        wave_accumulate_table<3>(table, stride, alive, alive_words, blocked);
    } else {
        wave_accumulate_table<4>(table, stride, alive, alive_words, blocked);
    }
}

auto wave_sweep(const std::string& stamp, const std::string& target, const int stamp_length, const int target_length, const int window_count, int* const order_data, int& order_size) -> int {
    const int out_words = word_index(window_count + static_cast<int>(kWordMask));
    const int stride = ((out_words + kVectorWords - 1) / kVectorWords) * kVectorWords;
    const int alive_words = word_index(target_length + static_cast<int>(kWordMask));
    const int vec_count = stride / kVectorWords;
    std::array<std::uint16_t, kMaxLength + 2> matches{};
    const int match_count = wave_find_initial_matches(stamp, target, stamp_length, matches.data());
    if (match_count == 0) {
        return 0;
    }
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
    wave_apply_initial_matches(matches.data(), match_count, stamp_length, order_data, order_size, removed_data, alive_data);
    alive_count = wave_count_alive(alive_data, alive_words);
    if (alive_count == 0) {
        std::reverse(order_data, order_data + order_size);
        return 1;
    }
    const long long wave_budget_units = (kWaveBudgetLengthFactor * static_cast<long long>(target_length))
        + ((static_cast<long long>(window_count) * static_cast<long long>(stamp_length)) / kWaveWorkDivisor);
    if (alive_count > target_length / kAliveGuardDivisor && static_cast<long long>(alive_count) * vec_count > wave_budget_units) {
        return -1;
    }
    std::array<std::uint64_t, kWaveRowTableSize> mismatch_bits;  // NOLINT(cppcoreguidelines-pro-type-member-init): only the base row and slots present in the stamp are written before use; zero-initializing the 7.8 KB table would add fixed cost
    auto* const row_table = mismatch_bits.data();
    std::array<int, kWaveLetterCount> letter_slots{};
    if (!wave_build_mismatch_rows(stamp, stamp_length, row_table, letter_slots.data())) {
        return 0;
    }
    const char* const target_data = target.data();
    std::array<std::uint64_t, kMaxWords> valid_words{};
    auto* const valid_data = valid_words.data();
    wave_prepare_valid_words(window_count, out_words, valid_data);
    std::array<std::uint64_t, kMaxWords> blocked{};
    auto* const blocked_data = blocked.data();
    alignas(kAvxBytes) static thread_local std::array<std::uint64_t, kWaveTableWords> s_wave_table;
    auto* const table_data = s_wave_table.data();
    bool use_table = false;
    long long wave_work_units = 0;
    const int slow_limit = std::max(2, stamp_length / kSlowWaveDivisor);
    int slow_waves = 0;
    while (alive_count > 0) {
        wave_work_units += static_cast<long long>(alive_count) * vec_count;
        if (wave_work_units > wave_budget_units && alive_count > target_length / kAliveGuardDivisor) {
            return -1;
        }
        const int alive_before = alive_count;
        if (use_table) {
            wave_accumulate_table_dispatch(vec_count, table_data, stride, alive_data, alive_words, blocked_data);
        } else {
            // NOLINTNEXTLINE(readability-suspicious-call-argument): mismatch rows source table and per-index wave table are distinct buffers in fixed API order
            wave_accumulate_dispatch(vec_count, row_table, letter_slots.data(), target_data, stamp_length, alive_data, alive_words, valid_data, blocked_data, table_data, stride);
            use_table = true;
        }
        if (!wave_apply_ready_masks(blocked_data, removed_data, out_words, stamp_length, valid_data, order_data, order_size, alive_data)) {
            return 0;
        }
        alive_count = wave_count_alive(alive_data, alive_words);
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
    std::reverse(order_data, order_data + order_size);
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
            std::array<int, kMaxLength + 2> wave_order_buf;  // NOLINT(cppcoreguidelines-pro-type-member-init): wave_sweep writes the first order_size entries before a successful copy; zero-initializing the 4 KB buffer would add fixed cost
            int wave_order_size = 0;
            const int wave_status = wave_sweep(stamp, target, stamp_length, target_length, window_count, wave_order_buf.data(), wave_order_size);
            if (wave_status == 1) {
                std::vector<int> result(static_cast<std::size_t>(wave_order_size));
                if (wave_order_size != 0) {
                    std::memcpy(result.data(), wave_order_buf.data(), static_cast<std::size_t>(wave_order_size) * sizeof(int));
                }
                return result;
            }
            if (wave_status == 0) {
                return {};
            }
        }
        return solve_incremental(stamp, target, stamp_length, target_length, window_count, avx2_available);
#else
        return solve_incremental(stamp, target, stamp_length, target_length, window_count, false);
#endif
    }

private:
    // NOLINTNEXTLINE(bugprone-easily-swappable-parameters): lengths and window count are positional dimensions passed from the single call site
    OPT_936_NOINLINE static auto solve_incremental(std::string& stamp, std::string& target, const int stamp_length, const int target_length, const int window_count, const bool avx2_available) -> std::vector<int> {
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
        (void)avx2_available;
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
