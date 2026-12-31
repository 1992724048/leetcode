#include <algorithm>
#include <bit>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <memory>
#include <span>
#include <vector>

namespace {

constexpr std::uint32_t radix_bits = 11;
constexpr std::uint32_t radix_size = std::uint32_t{1} << radix_bits;
constexpr std::uint32_t radix_mask = radix_size - 1;
constexpr std::uint32_t key_bits = static_cast<std::uint32_t>(std::numeric_limits<std::uint32_t>::digits);
constexpr std::uint32_t sign_bit = std::uint32_t{1} << (key_bits - 1);
constexpr std::uint32_t index_bits = 32;
constexpr std::size_t word_bits = 64;
constexpr std::size_t single_bit = 1;
constexpr std::size_t top_bit_offset = word_bits - single_bit;
constexpr double half_scale = 0.5;

auto sort_key(const int value) -> std::uint32_t {
    return std::bit_cast<std::uint32_t>(value) ^ sign_bit;
}

auto pack_entry(const std::uint32_t key, const std::uint32_t index) -> std::uint64_t {
    return (static_cast<std::uint64_t>(key) << index_bits) | index;
}

auto entry_value(const std::uint64_t packed) -> int {
    const auto key = static_cast<std::uint32_t>(packed >> index_bits);
    return std::bit_cast<int>(key ^ sign_bit);
}

auto entry_index(const std::uint64_t packed) -> int {
    return static_cast<int>(static_cast<std::uint32_t>(packed));
}

struct RadixBuffers {
    std::span<std::uint64_t> entries;
    std::span<std::uint64_t> scratch;
};

auto radix_sort_entries(const RadixBuffers buffers, const std::uint32_t spread) -> std::span<std::uint64_t> {
    std::vector<std::uint32_t> offsets(radix_size, 0);
    const std::size_t total = buffers.entries.size();
    std::span<std::uint64_t> source = buffers.entries;
    std::span<std::uint64_t> target = buffers.scratch;

    for (std::uint32_t shift = 0; shift < key_bits && (spread >> shift) != 0; shift += radix_bits) {
        std::ranges::fill(offsets, 0);
        std::uint32_t* offset_data = offsets.data();
        const std::uint64_t* source_data = source.data();
        std::uint64_t* target_data = target.data();

        for (std::size_t i = 0; i < total; ++i) {
            const auto digit = static_cast<std::uint32_t>(source_data[i] >> (index_bits + shift)) & radix_mask;
            ++offset_data[digit];
        }

        std::uint32_t running = 0;
        for (std::size_t bucket = 0; bucket < radix_size; ++bucket) {
            const std::uint32_t bucket_size = offset_data[bucket];
            offset_data[bucket] = running;
            running += bucket_size;
        }

        for (std::size_t i = 0; i < total; ++i) {
            const std::uint64_t packed = source_data[i];
            const auto digit = static_cast<std::uint32_t>(packed >> (index_bits + shift)) & radix_mask;
            const std::uint32_t slot = offset_data[digit];
            target_data[slot] = packed;
            offset_data[digit] = slot + 1;
        }

        std::swap(source, target);
    }

    return source;
}

class PresentSet {
public:
    explicit PresentSet(std::size_t bit_count)
        : words_((bit_count + word_bits - 1) / word_bits, 0),
          summary_((words_.size() + word_bits - 1) / word_bits, 0) {}

    void insert(std::size_t bit) {
        const std::size_t word_index = bit / word_bits;
        if (words_[word_index] == 0) {
            summary_[word_index / word_bits] |= std::uint64_t{1} << (word_index % word_bits);
        }
        words_[word_index] |= std::uint64_t{1} << (bit % word_bits);
    }

    void erase(std::size_t bit) {
        const std::size_t word_index = bit / word_bits;
        words_[word_index] &= ~(std::uint64_t{1} << (bit % word_bits));
        if (words_[word_index] == 0) {
            summary_[word_index / word_bits] &= ~(std::uint64_t{1} << (word_index % word_bits));
        }
    }

    [[nodiscard]] auto next_set(std::size_t bit) const -> std::size_t {
        const std::size_t word_index = bit / word_bits;
        const std::uint64_t word_candidates = words_[word_index] & above_mask(bit % word_bits);
        if (word_candidates != 0) {
            return (word_index * word_bits) + static_cast<std::size_t>(std::countr_zero(word_candidates));
        }

        const std::size_t summary_index = word_index / word_bits;
        const std::uint64_t summary_candidates = summary_[summary_index] & above_mask(word_index % word_bits);
        if (summary_candidates != 0) {
            const std::size_t next_word = (summary_index * word_bits) + static_cast<std::size_t>(std::countr_zero(summary_candidates));
            return (next_word * word_bits) + static_cast<std::size_t>(std::countr_zero(words_[next_word]));
        }

        for (std::size_t index = summary_index + 1; index < summary_.size(); ++index) {
            if (summary_[index] != 0) {
                const std::size_t next_word = (index * word_bits) + static_cast<std::size_t>(std::countr_zero(summary_[index]));
                return (next_word * word_bits) + static_cast<std::size_t>(std::countr_zero(words_[next_word]));
            }
        }

        return words_.size() * word_bits;
    }

    [[nodiscard]] auto prev_set(std::size_t bit) const -> std::size_t {
        const std::size_t word_index = bit / word_bits;
        const std::uint64_t word_candidates = words_[word_index] & below_mask(bit % word_bits);
        if (word_candidates != 0) {
            return (word_index * word_bits) + top_bit_offset - static_cast<std::size_t>(std::countl_zero(word_candidates));
        }

        const std::size_t summary_index = word_index / word_bits;
        const std::uint64_t summary_candidates = summary_[summary_index] & below_mask(word_index % word_bits);
        if (summary_candidates != 0) {
            const std::size_t prev_word = (summary_index * word_bits) + top_bit_offset - static_cast<std::size_t>(std::countl_zero(summary_candidates));
            return (prev_word * word_bits) + top_bit_offset - static_cast<std::size_t>(std::countl_zero(words_[prev_word]));
        }

        for (std::size_t index = summary_index; index-- > 0;) {
            if (summary_[index] != 0) {
                const std::size_t prev_word = (index * word_bits) + top_bit_offset - static_cast<std::size_t>(std::countl_zero(summary_[index]));
                return (prev_word * word_bits) + top_bit_offset - static_cast<std::size_t>(std::countl_zero(words_[prev_word]));
            }
        }

        return words_.size() * word_bits;
    }

private:
    static auto above_mask(std::size_t offset) -> std::uint64_t {
        return (~std::uint64_t{0} << offset) & ~(std::uint64_t{1} << offset);
    }

    static auto below_mask(std::size_t offset) -> std::uint64_t {
        return (std::uint64_t{1} << offset) - std::uint64_t{1};
    }

    std::vector<std::uint64_t> words_;
    std::vector<std::uint64_t> summary_;
};

struct RankTables {
    std::span<int> values;
    std::span<int> ranks;
};

auto extract_ranks(const std::span<const std::uint64_t> sorted, const RankTables tables) -> std::size_t {
    std::size_t distinct = 0;
    int previous_value = 0;
    for (std::size_t pos = 0; pos < sorted.size(); ++pos) {
        const std::uint64_t packed = sorted[pos];
        const int value = entry_value(packed);
        if (pos == 0 || value != previous_value) {
            tables.values[distinct] = value;
            previous_value = value;
            ++distinct;
        }
        tables.ranks[entry_index(packed)] = static_cast<int>(distinct - 1);
    }

    return distinct;
}

struct MedianCursor {
    int rank;
    int below;
};

auto find_initial_median(const int* freq, const int left_order) -> MedianCursor {
    MedianCursor cursor{.rank = 0, .below = 0};
    while (cursor.below + freq[cursor.rank] < left_order) {
        cursor.below += freq[cursor.rank];
        ++cursor.rank;
    }

    return cursor;
}

}  // namespace

class Solution {
public:
    auto medianSlidingWindow(std::vector<int>& nums, int k) -> std::vector<double> {  // NOLINT(readability-convert-member-functions-to-static,readability-identifier-length): LeetCode template fixes the non-static member signature and parameter name k
        const int count = static_cast<int>(nums.size());
        const int window_count = (count - k) + 1;
        std::vector<double> medians;

        if (k == 1) {
            medians.assign(nums.begin(), nums.end());
            return medians;
        }

        const auto total = static_cast<std::size_t>(count);
        // NOLINTNEXTLINE(cppcoreguidelines-avoid-c-arrays,modernize-avoid-c-arrays): overwrite-only scratch buffers skip zero-initialization
        const auto entries_buffer = std::make_unique_for_overwrite<std::uint64_t[]>(total);
        // NOLINTNEXTLINE(cppcoreguidelines-avoid-c-arrays,modernize-avoid-c-arrays): overwrite-only scratch buffers skip zero-initialization
        const auto scratch_buffer = std::make_unique_for_overwrite<std::uint64_t[]>(total);
        const std::span<std::uint64_t> entries(entries_buffer.get(), total);
        const std::span<std::uint64_t> scratch(scratch_buffer.get(), total);

        const std::uint32_t first_key = sort_key(nums.front());
        std::uint32_t spread = 0;
        for (std::size_t i = 0; i < total; ++i) {
            const std::uint32_t key = sort_key(nums[i]);
            entries[i] = pack_entry(key, static_cast<std::uint32_t>(i));
            spread |= key ^ first_key;
        }

        const std::span<std::uint64_t> sorted = radix_sort_entries(RadixBuffers{.entries = entries, .scratch = scratch}, spread);

        std::vector<int> values(total);
        std::vector<int> ranks(total);
        const std::size_t distinct = extract_ranks(sorted, RankTables{.values = values, .ranks = ranks});

        std::vector<int> frequencies(distinct, 0);
        PresentSet present(distinct);
        int* freq = frequencies.data();

        medians.resize(static_cast<std::size_t>(window_count));
        double* out = medians.data();

        const bool even_window = (k % 2 == 0);
        const int left_order = even_window ? (k / 2) : ((k / 2) + 1);
        const int* rank_data = ranks.data();
        const int* value_data = values.data();

        for (int i = 0; i < k; ++i) {
            const int rank = rank_data[i];
            if (freq[rank] == 0) {
                present.insert(static_cast<std::size_t>(rank));
            }
            ++freq[rank];
        }
        MedianCursor cursor = find_initial_median(freq, left_order);

        // Changing the window by one removal and one insertion moves the k-th
        // order statistic at most to the adjacent present rank, so the median
        // is tracked in place instead of being re-queried per window.
        for (int start = 0; start < window_count; ++start) {
            const int median_value = value_data[cursor.rank];
            if (!even_window) {
                out[start] = static_cast<double>(median_value);
            } else {
                const int right_rank = (cursor.below + freq[cursor.rank] > left_order)
                                           ? cursor.rank
                                           : static_cast<int>(present.next_set(static_cast<std::size_t>(cursor.rank)));
                const std::int64_t pair_sum = static_cast<std::int64_t>(median_value) + static_cast<std::int64_t>(value_data[right_rank]);
                out[start] = static_cast<double>(pair_sum) * half_scale;
            }

            if (start + 1 == window_count) {
                break;
            }

            const int leaving = rank_data[start];
            --freq[leaving];
            if (freq[leaving] == 0) {
                present.erase(static_cast<std::size_t>(leaving));
            }
            cursor.below -= static_cast<int>(leaving < cursor.rank);

            const int entering = rank_data[start + k];
            if (freq[entering] == 0) {
                present.insert(static_cast<std::size_t>(entering));
            }
            ++freq[entering];
            cursor.below += static_cast<int>(entering < cursor.rank);

            while (cursor.below >= left_order) {
                cursor.rank = static_cast<int>(present.prev_set(static_cast<std::size_t>(cursor.rank)));
                cursor.below -= freq[cursor.rank];
            }
            while (cursor.below + freq[cursor.rank] < left_order) {
                cursor.below += freq[cursor.rank];
                cursor.rank = static_cast<int>(present.next_set(static_cast<std::size_t>(cursor.rank)));
            }
        }

        return medians;
    }
};
