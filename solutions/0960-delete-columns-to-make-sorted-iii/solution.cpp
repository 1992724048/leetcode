#include <algorithm>
#include <array>
#include <bit>
#include <cstddef>
#include <cstdint>
#include <string>
#include <utility>
#include <vector>

#if defined(__SSE2__) || defined(_M_X64)
#include <emmintrin.h>
#endif

namespace {

constexpr std::size_t kMaxBitsetColumns = 128;
constexpr std::size_t kSingleWordColumns = 64;
constexpr std::size_t kWordBits = 64;
constexpr std::size_t kAlphabetSize = 26;
constexpr char kFirstLetter = 'a';

template <std::size_t kWordCount>
using WordArray = std::array<std::uint64_t, kWordCount>;

template <std::size_t kWordCount>
using BucketArray = std::array<WordArray<kWordCount>, kAlphabetSize>;

template <std::size_t kWordCount>
using CompatibleArray = std::array<WordArray<kWordCount>, kMaxBitsetColumns>;

auto letter_index(const char letter) -> std::size_t {
    return static_cast<std::size_t>(static_cast<unsigned char>(letter) - static_cast<unsigned char>(kFirstLetter));
}

auto letter_char(const std::size_t letter) -> char {
    return static_cast<char>(static_cast<unsigned char>(kFirstLetter) + letter);
}

auto row_is_sorted(const std::string& row, const std::size_t column_count) -> bool {
    std::size_t col = 0;
#if defined(__SSE2__) || defined(_M_X64)
    constexpr std::size_t kVectorBytes = 16;
    constexpr int kAllLanesMask = 0xFFFF;
    const __m128i zero = _mm_setzero_si128();
    for (; col + kVectorBytes < column_count; col += kVectorBytes) {
        const __m128i previous = _mm_loadu_si128(reinterpret_cast<const __m128i*>(row.data() + col));
        const __m128i current = _mm_loadu_si128(reinterpret_cast<const __m128i*>(row.data() + col + 1));
        const __m128i got_descent = _mm_subs_epu8(previous, current);
        const int sorted_lanes = _mm_movemask_epi8(_mm_cmpeq_epi8(got_descent, zero));
        if (sorted_lanes != kAllLanesMask) {
            return false;
        }
    }
#endif
    for (; col + 1 < column_count; ++col) {
        if (row[col] > row[col + 1]) {
            return false;
        }
    }
    return true;
}

template <std::size_t kWordCount>
auto init_compatible(const std::size_t column_count) -> CompatibleArray<kWordCount> {
    CompatibleArray<kWordCount> compatible{};
    auto* rows = compatible.data();
    for (std::size_t col = 0; col < column_count; ++col) {
        auto* words = rows[col].data();
        if (col < kWordBits) {
            words[0] = (std::uint64_t{1} << col) - 1;
        } else if constexpr (kWordCount > 1) {
            words[0] = ~std::uint64_t{0};
            words[1] = (std::uint64_t{1} << (col - kWordBits)) - 1;
        }
    }
    return compatible;
}

template <std::size_t kWordCount>
auto find_best_predecessor(const WordArray<kWordCount>& compatible, const int* longest_chain) -> int {
    int best = 0;
    const auto* words = compatible.data();
    for (std::size_t word = kWordCount; word-- > 0;) {
        const std::size_t word_base = word * kWordBits;
        std::uint64_t mask = words[word];
        while (mask != 0) {
            const auto bit = static_cast<std::size_t>(std::bit_width(mask) - 1);
            const std::size_t previous = word_base + bit;
            best = std::max(best, longest_chain[previous]);
            if (std::cmp_greater_equal(best, previous)) {
                return best;
            }
            mask ^= std::bit_floor(mask);
        }
    }
    return best;
}

template <std::size_t kWordCount>
auto build_row_buckets(const std::string& row,
                       const std::size_t column_count,
                       BucketArray<kWordCount>& buckets,
                       std::uint8_t* column_letters) -> std::uint32_t {
    std::uint32_t presence = 0;
    auto* bucket_rows = buckets.data();
    for (std::size_t col = 0; col < column_count; ++col) {
        const std::size_t letter = letter_index(row[col]);
        column_letters[col] = static_cast<std::uint8_t>(letter);
        presence |= std::uint32_t{1} << letter;
    }

    std::uint32_t remaining = presence;
#if defined(__SSE2__) || defined(_M_X64)
    constexpr std::size_t kVectorBytes = 16;
    while (remaining != 0) {
        const auto letter = static_cast<std::size_t>(std::bit_width(remaining) - 1);
        const __m128i target = _mm_set1_epi8(letter_char(letter));
        auto* words = bucket_rows[letter].data();
        for (std::size_t word = 0; word < kWordCount; ++word) {
            const std::size_t begin = word * kWordBits;
            if (begin >= column_count) {
                words[word] = 0;
                continue;
            }
            const std::size_t end = begin + kWordBits < column_count ? begin + kWordBits : column_count;
            std::uint64_t mask = 0;
            std::size_t col = begin;
            for (; col + kVectorBytes <= end; col += kVectorBytes) {
                const __m128i block = _mm_loadu_si128(reinterpret_cast<const __m128i*>(row.data() + col));
                const auto matches = static_cast<unsigned>(_mm_movemask_epi8(_mm_cmpeq_epi8(block, target)));
                mask |= static_cast<std::uint64_t>(matches) << (col - begin);
            }
            for (; col < end; ++col) {
                if (row[col] == letter_char(letter)) {
                    mask |= std::uint64_t{1} << (col - begin);
                }
            }
            words[word] = mask;
        }
        remaining ^= std::bit_floor(remaining);
    }
#else
    while (remaining != 0) {
        const auto letter = static_cast<std::size_t>(std::bit_width(remaining) - 1);
        bucket_rows[letter] = WordArray<kWordCount>{};
        remaining ^= std::bit_floor(remaining);
    }
    for (std::size_t col = 0; col < column_count; ++col) {
        const std::size_t letter = column_letters[col];
        auto* words = bucket_rows[letter].data();
        words[col / kWordBits] |= std::uint64_t{1} << (col % kWordBits);
    }
#endif
    return presence;
}

template <std::size_t kWordCount>
auto any_compatible(const CompatibleArray<kWordCount>& compatible, const std::size_t column_count) -> bool {
    const auto* rows = compatible.data();
    for (std::size_t col = 1; col < column_count; ++col) {
        const auto* words = rows[col].data();
        for (std::size_t word = 0; word < kWordCount; ++word) {
            if (words[word] != 0) {
                return true;
            }
        }
    }
    return false;
}

template <std::size_t kWordCount>
auto solve_bitset(const std::vector<std::string>& strs, const std::size_t column_count) -> int {
    constexpr std::size_t kSaturationCheckInterval = 8;
    auto compatible = init_compatible<kWordCount>(column_count);
    auto* compatible_rows = compatible.data();
    BucketArray<kWordCount> buckets{};
    BucketArray<kWordCount> greater_masks{};
    std::array<std::uint8_t, kMaxBitsetColumns> column_letters{};
    auto* bucket_rows = buckets.data();
    auto* greater_rows = greater_masks.data();
    auto* letters = column_letters.data();
    std::size_t unsorted_rows = 0;
    const std::string* last_processed = nullptr;

    for (const std::string& row : strs) {
        if (row_is_sorted(row, column_count)) {
            continue;
        }
        if (last_processed != nullptr && row == *last_processed) {
            continue;
        }

        const std::uint32_t presence = build_row_buckets(row, column_count, buckets, letters);
        WordArray<kWordCount> running{};
        auto* running_words = running.data();
        std::uint32_t remaining = presence;
        while (remaining != 0) {
            const auto letter = static_cast<std::size_t>(std::bit_width(remaining) - 1);
            auto* greater_words = greater_rows[letter].data();
            const auto* bucket_words = bucket_rows[letter].data();
            for (std::size_t word = 0; word < kWordCount; ++word) {
                greater_words[word] = running_words[word];
                running_words[word] |= bucket_words[word];
            }
            remaining ^= std::bit_floor(remaining);
        }

        for (std::size_t col = 0; col < column_count; ++col) {
            const auto* greater_words = greater_rows[letters[col]].data();
            auto* target_words = compatible_rows[col].data();
            for (std::size_t word = 0; word < kWordCount; ++word) {
                target_words[word] &= ~greater_words[word];
            }
        }

        last_processed = &row;
        ++unsorted_rows;
        if (unsorted_rows % kSaturationCheckInterval == 0 && !any_compatible(compatible, column_count)) {
            return static_cast<int>(column_count) - 1;
        }
    }

    std::array<int, kMaxBitsetColumns> longest_chain{};
    auto* chain = longest_chain.data();
    int best_chain = 0;
    for (std::size_t col = 0; col < column_count; ++col) {
        const int previous_best = find_best_predecessor(compatible_rows[col], chain);
        const int current = previous_best + 1;
        chain[col] = current;
        best_chain = std::max(best_chain, current);
    }

    return static_cast<int>(column_count) - best_chain;
}

auto solve_naive(const std::vector<std::string>& strs, const std::size_t column_count) -> int {
    std::vector<int> longest_chain(column_count, 1);
    int best_chain = 0;
    for (std::size_t current = 0; current < column_count; ++current) {
        for (std::size_t previous = 0; previous < current; ++previous) {
            bool compatible = true;
            for (const std::string& row : strs) {
                if (row[previous] > row[current]) {
                    compatible = false;
                    break;
                }
            }
            if (compatible) {
                longest_chain[current] = std::max(longest_chain[current], longest_chain[previous] + 1);
            }
        }
        best_chain = std::max(best_chain, longest_chain[current]);
    }
    return static_cast<int>(column_count) - best_chain;
}

}  // namespace

class Solution {
public:
    auto minDeletionSize(std::vector<std::string>& strs) -> int {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        if (strs.empty() || strs[0].size() < 2) {
            return 0;
        }
        const std::size_t column_count = strs[0].size();
        if (column_count <= kSingleWordColumns) {
            return solve_bitset<1>(strs, column_count);
        }
        if (column_count <= kMaxBitsetColumns) {
            return solve_bitset<2>(strs, column_count);
        }
        return solve_naive(strs, column_count);
    }
};
