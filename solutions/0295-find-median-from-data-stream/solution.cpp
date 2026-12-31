#include <bit>
#include <cstddef>
#include <cstdint>
#include <vector>

namespace {

constexpr double average_divisor = 2.0;
constexpr int value_min = -100000;
constexpr int value_max = 100000;
constexpr int value_range = value_max - value_min + 1;
constexpr std::size_t value_count = static_cast<std::size_t>(value_range);
constexpr std::size_t word_bits = 64;
constexpr std::size_t level0_word_count = (value_count + word_bits - 1) / word_bits;
constexpr std::size_t level1_word_count = (level0_word_count + word_bits - 1) / word_bits;

static_assert(level1_word_count <= word_bits, "top level summary must fit one word");

// 掩码覆盖位 [0, bit_index)，bit_index 取值 0..64
constexpr auto lower_bits_mask(const std::size_t bit_index) -> std::uint64_t {
    if (bit_index == 0) {
        return 0;
    }
    return ~std::uint64_t{0} >> (word_bits - bit_index);
}

// 掩码覆盖位 [bit_index, 64)，bit_index 取值 0..64
constexpr auto upper_bits_mask(const std::size_t bit_index) -> std::uint64_t {
    return ~lower_bits_mask(bit_index);
}

constexpr auto to_value_index(const int num) -> std::size_t {
    return static_cast<std::size_t>(num - value_min);
}

constexpr auto to_value(const std::size_t index) -> int {
    return static_cast<int>(index) + value_min;
}

}  // namespace

class MedianFinder {
public:
    MedianFinder() : freq_(value_count), level0_words_(level0_word_count), level1_words_(level1_word_count) {}

    void addNum(int num) {
        const std::size_t index = to_value_index(num);
        if (freq_[index] == 0) {
            mark_occupied(index);
        }
        ++freq_[index];

        if (size_ == 0) {
            median_index_ = index;
            size_ = 1;
            return;
        }

        ++size_;
        if (index < median_index_) {
            ++less_count_;
        }

        const std::uint32_t lower_rank = (size_ + 1) / 2;
        if (less_count_ >= lower_rank) {
            const std::size_t previous = find_previous(median_index_ - 1);
            less_count_ -= freq_[previous];
            median_index_ = previous;
        } else if (less_count_ + freq_[median_index_] < lower_rank) {
            less_count_ += freq_[median_index_];
            median_index_ = find_next(median_index_ + 1);
        }
    }

    [[nodiscard]] auto findMedian() const -> double {
        if ((size_ & 1U) != 0) {
            return static_cast<double>(to_value(median_index_));
        }

        const std::uint32_t lower_rank = (size_ + 1) / 2;
        std::size_t upper_index = median_index_;
        if (less_count_ + freq_[median_index_] < lower_rank + 1) {
            upper_index = find_next(median_index_ + 1);
        }

        return (static_cast<double>(to_value(median_index_)) + static_cast<double>(to_value(upper_index))) / average_divisor;
    }

private:
    void mark_occupied(const std::size_t index) {
        const std::size_t level0_index = index / word_bits;
        if (level0_words_[level0_index] == 0) {
            const std::size_t level1_index = level0_index / word_bits;
            if (level1_words_[level1_index] == 0) {
                top_word_ |= std::uint64_t{1} << level1_index;
            }
            level1_words_[level1_index] |= std::uint64_t{1} << (level0_index % word_bits);
        }
        level0_words_[level0_index] |= std::uint64_t{1} << (index % word_bits);
    }

    [[nodiscard]] auto find_next(const std::size_t index) const -> std::size_t {
        const std::size_t level0_index = index / word_bits;
        const std::uint64_t level0_mask = level0_words_[level0_index] & upper_bits_mask(index % word_bits);
        if (level0_mask != 0) {
            return (level0_index * word_bits) + static_cast<std::size_t>(std::countr_zero(level0_mask));
        }

        const std::size_t level1_index = level0_index / word_bits;
        const std::uint64_t level1_mask = level1_words_[level1_index] & upper_bits_mask((level0_index % word_bits) + 1);
        if (level1_mask != 0) {
            const std::size_t next_level0 = (level1_index * word_bits) + static_cast<std::size_t>(std::countr_zero(level1_mask));
            return (next_level0 * word_bits) + static_cast<std::size_t>(std::countr_zero(level0_words_[next_level0]));
        }

        const auto next_level1 = static_cast<std::size_t>(std::countr_zero(top_word_ & upper_bits_mask(level1_index + 1)));
        const std::size_t next_level0 = (next_level1 * word_bits) + static_cast<std::size_t>(std::countr_zero(level1_words_[next_level1]));
        return (next_level0 * word_bits) + static_cast<std::size_t>(std::countr_zero(level0_words_[next_level0]));
    }

    [[nodiscard]] auto find_previous(const std::size_t index) const -> std::size_t {
        const std::size_t level0_index = index / word_bits;
        const std::uint64_t level0_mask = level0_words_[level0_index] & lower_bits_mask((index % word_bits) + 1);
        if (level0_mask != 0) {
            return (level0_index * word_bits) + static_cast<std::size_t>(std::bit_width(level0_mask) - 1);
        }

        const std::size_t level1_index = level0_index / word_bits;
        const std::uint64_t level1_mask = level1_words_[level1_index] & lower_bits_mask(level0_index % word_bits);
        if (level1_mask != 0) {
            const std::size_t prev_level0 = (level1_index * word_bits) + static_cast<std::size_t>(std::bit_width(level1_mask) - 1);
            return (prev_level0 * word_bits) + static_cast<std::size_t>(std::bit_width(level0_words_[prev_level0]) - 1);
        }

        const auto prev_level1 = static_cast<std::size_t>(std::bit_width(top_word_ & lower_bits_mask(level1_index)) - 1);
        const std::size_t prev_level0 = (prev_level1 * word_bits) + static_cast<std::size_t>(std::bit_width(level1_words_[prev_level1]) - 1);
        return (prev_level0 * word_bits) + static_cast<std::size_t>(std::bit_width(level0_words_[prev_level0]) - 1);
    }

    // 题面约束值域 [-1e5, 1e5]、调用总数 ≤ 5e4，单值计数不超过 uint16_t 上限
    std::vector<std::uint16_t> freq_;
    std::vector<std::uint64_t> level0_words_;
    std::vector<std::uint64_t> level1_words_;
    std::uint64_t top_word_ = 0;
    std::size_t median_index_ = 0;
    std::uint32_t size_ = 0;
    std::uint32_t less_count_ = 0;
};
