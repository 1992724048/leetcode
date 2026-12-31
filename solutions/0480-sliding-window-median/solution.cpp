#include <algorithm>
#include <bit>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <vector>

namespace {

constexpr std::uint32_t radix_bits = 11;
constexpr std::uint32_t radix_size = std::uint32_t{1} << radix_bits;
constexpr std::uint32_t radix_mask = radix_size - 1;
constexpr std::uint32_t key_bits = static_cast<std::uint32_t>(std::numeric_limits<std::uint32_t>::digits);
constexpr std::uint32_t sign_bit = std::uint32_t{1} << (key_bits - 1);
constexpr std::size_t word_bits = 64;
constexpr std::size_t single_bit = 1;

struct ValueIndex {
    int value;
    int index;
};

struct OrderHit {
    std::size_t index;
    int within;
};

void radix_sort_values(std::vector<ValueIndex>& entries) {
    std::vector<ValueIndex> scratch(entries.size());
    std::vector<std::size_t> offsets(radix_size);

    for (std::uint32_t shift = 0; shift < key_bits; shift += radix_bits) {
        std::ranges::fill(offsets, 0);
        for (const ValueIndex& entry : entries) {
            const std::uint32_t key = static_cast<std::uint32_t>(entry.value) ^ sign_bit;
            ++offsets[(key >> shift) & radix_mask];
        }

        std::size_t total = 0;
        for (std::size_t& offset : offsets) {
            const std::size_t bucket_size = offset;
            offset = total;
            total += bucket_size;
        }

        for (const ValueIndex& entry : entries) {
            const std::uint32_t key = static_cast<std::uint32_t>(entry.value) ^ sign_bit;
            const std::uint32_t digit = (key >> shift) & radix_mask;
            scratch[offsets[digit]] = entry;
            ++offsets[digit];
        }

        entries.swap(scratch);
    }
}

void fenwick_insert(std::vector<int>& tree, std::size_t index) {
    for (std::size_t pos = index; pos < tree.size(); pos += pos & (~pos + 1)) {
        ++tree[pos];
    }
}

void fenwick_erase(std::vector<int>& tree, std::size_t index) {
    for (std::size_t pos = index; pos < tree.size(); pos += pos & (~pos + 1)) {
        --tree[pos];
    }
}

auto fenwick_find(const std::vector<int>& tree, int order) -> OrderHit {
    std::size_t index = 0;
    for (std::size_t step = std::bit_floor(tree.size() - 1); step > 0; step >>= single_bit) {
        const std::size_t next = index + step;
        if (next < tree.size() && tree[next] < order) {
            index = next;
            order -= tree[next];
        }
    }

    return OrderHit{.index = index, .within = order};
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
        const std::uint64_t word_candidates = words_[word_index] & higher_bits_mask(bit % word_bits);
        if (word_candidates != 0) {
            return (word_index * word_bits) + static_cast<std::size_t>(std::countr_zero(word_candidates));
        }

        const std::size_t summary_index = word_index / word_bits;
        const std::uint64_t summary_candidates = summary_[summary_index] & higher_bits_mask(word_index % word_bits);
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

private:
    static auto higher_bits_mask(std::size_t offset) -> std::uint64_t {
        return (~std::uint64_t{0} << offset) & ~(std::uint64_t{1} << offset);
    }

    std::vector<std::uint64_t> words_;
    std::vector<std::uint64_t> summary_;
};

}  // namespace

class Solution {
public:
    auto medianSlidingWindow(std::vector<int>& nums, int k) -> std::vector<double> {  // NOLINT(readability-convert-member-functions-to-static,readability-identifier-length): LeetCode template fixes the non-static member signature and parameter name k
        const int count = static_cast<int>(nums.size());
        const int window_count = (count - k) + 1;
        std::vector<double> medians;
        medians.reserve(static_cast<std::size_t>(window_count));

        if (k == 1) {
            medians.assign(nums.begin(), nums.end());
            return medians;
        }

        std::vector<ValueIndex> entries(static_cast<std::size_t>(count));
        for (int i = 0; i < count; ++i) {
            entries[static_cast<std::size_t>(i)] = ValueIndex{.value = nums[static_cast<std::size_t>(i)], .index = i};
        }
        radix_sort_values(entries);

        std::vector<int> values;
        values.reserve(entries.size());
        std::vector<int> ranks(static_cast<std::size_t>(count));
        for (std::size_t pos = 0; pos < entries.size(); ++pos) {
            const ValueIndex& entry = entries[pos];
            if (pos == 0 || entry.value != values.back()) {
                values.push_back(entry.value);
            }
            ranks[static_cast<std::size_t>(entry.index)] = static_cast<int>(values.size());
        }

        const std::size_t distinct_count = values.size();
        std::vector<int> tree(distinct_count + 1, 0);
        std::vector<int> frequencies(distinct_count, 0);
        PresentSet present(distinct_count);

        const bool even_window = (k % 2 == 0);
        const int left_order = even_window ? (k / 2) : ((k / 2) + 1);
        constexpr int even_divisor = 2;

        auto activate = [&](int rank) -> void {
            const auto bucket = static_cast<std::size_t>(rank - 1);
            if (frequencies[bucket] == 0) {
                present.insert(bucket);
            }

            ++frequencies[bucket];
            fenwick_insert(tree, bucket + 1);
        };

        auto deactivate = [&](int rank) -> void {
            const auto bucket = static_cast<std::size_t>(rank - 1);
            --frequencies[bucket];
            if (frequencies[bucket] == 0) {
                present.erase(bucket);
            }

            fenwick_erase(tree, bucket + 1);
        };

        for (int i = 0; i < count; ++i) {
            activate(ranks[static_cast<std::size_t>(i)]);
            if (i >= k) {
                deactivate(ranks[static_cast<std::size_t>(i - k)]);
            }

            if (i < k - 1) {
                continue;
            }

            const OrderHit left_hit = fenwick_find(tree, left_order);
            if (!even_window) {
                medians.push_back(static_cast<double>(values[left_hit.index]));
                continue;
            }

            const std::size_t right_index = (left_hit.within < frequencies[left_hit.index])
                                                ? left_hit.index
                                                : present.next_set(left_hit.index);
            const std::int64_t left_value = values[left_hit.index];
            const std::int64_t right_value = values[right_index];
            medians.push_back(static_cast<double>(left_value + right_value) / static_cast<double>(even_divisor));
        }

        return medians;
    }
};
