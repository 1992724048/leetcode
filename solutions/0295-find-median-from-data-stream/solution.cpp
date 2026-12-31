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

constexpr auto to_value_index(const int num) -> std::size_t {
    return static_cast<std::size_t>(num - value_min);
}

constexpr auto to_value(const std::size_t index) -> int {
    return static_cast<int>(index) + value_min;
}

constexpr auto to_median_bits(const int value) -> std::uint64_t {
    return std::bit_cast<std::uint64_t>(static_cast<double>(value));
}

constexpr auto to_median_bits(const double value) -> std::uint64_t {
    return std::bit_cast<std::uint64_t>(value);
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
            size_ = 1;
            median_index_ = index;
            median_count_ = 1;
            median_bits_ = to_median_bits(num);
            return;
        }

        ++size_;
        ++pending_count_;
        pending_less_ += static_cast<std::uint32_t>(index < median_index_);
    }

    [[nodiscard]] auto findMedian() const -> double {
        if (pending_count_ != 0) {
            refresh_median();
        }
        return std::bit_cast<double>(median_bits_);
    }

private:
    // 中位数维护延迟到查询时执行：批量应用待处理增量并沿位图移动到目标秩
    void refresh_median() const {
        const std::uint32_t lower_rank = (size_ + 1) / 2;
        less_count_ += pending_less_;
        median_count_ = freq_[median_index_];

        while (less_count_ >= lower_rank) {
            median_index_ = find_previous(median_index_ - 1);
            median_count_ = freq_[median_index_];
            less_count_ -= median_count_;
        }
        while (less_count_ + median_count_ < lower_rank) {
            less_count_ += median_count_;
            median_index_ = find_next(median_index_ + 1);
            median_count_ = freq_[median_index_];
        }

        if ((size_ & 1U) != 0) {
            median_bits_ = to_median_bits(to_value(median_index_));
        } else {
            std::size_t upper_index = median_index_;
            if (less_count_ + median_count_ < lower_rank + 1) {
                upper_index = find_next(median_index_ + 1);
            }
            median_bits_ = to_median_bits(
                (static_cast<double>(to_value(median_index_)) + static_cast<double>(to_value(upper_index))) /
                average_divisor);
        }

        pending_count_ = 0;
        pending_less_ = 0;
    }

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
        const std::uint64_t level0_bits = level0_words_[level0_index] >> (index % word_bits);
        if (level0_bits != 0) {
            return index + static_cast<std::size_t>(std::countr_zero(level0_bits));
        }

        const std::size_t level1_index = level0_index / word_bits;
        const std::uint64_t level1_bits = (level1_words_[level1_index] >> (level0_index % word_bits)) >> 1U;
        if (level1_bits != 0) {
            const std::size_t next_level0 = level0_index + 1 + static_cast<std::size_t>(std::countr_zero(level1_bits));
            return (next_level0 * word_bits) + static_cast<std::size_t>(std::countr_zero(level0_words_[next_level0]));
        }

        const std::uint64_t top_bits = top_word_ >> (level1_index + 1);
        const std::size_t next_level1 = level1_index + 1 + static_cast<std::size_t>(std::countr_zero(top_bits));
        const std::size_t next_level0 =
            (next_level1 * word_bits) + static_cast<std::size_t>(std::countr_zero(level1_words_[next_level1]));
        return (next_level0 * word_bits) + static_cast<std::size_t>(std::countr_zero(level0_words_[next_level0]));
    }

    [[nodiscard]] auto find_previous(const std::size_t index) const -> std::size_t {
        const std::size_t level0_index = index / word_bits;
        const std::size_t level0_offset = index % word_bits;
        const std::uint64_t level0_bits = level0_words_[level0_index] << (word_bits - 1 - level0_offset);
        if (level0_bits != 0) {
            return index - static_cast<std::size_t>(std::countl_zero(level0_bits));
        }

        const std::size_t level1_index = level0_index / word_bits;
        const std::size_t level1_offset = level0_index % word_bits;
        const std::uint64_t level1_bits = (level1_words_[level1_index] << (word_bits - 1 - level1_offset)) << 1U;
        if (level1_bits != 0) {
            const std::size_t prev_level0 = level0_index - 1 - static_cast<std::size_t>(std::countl_zero(level1_bits));
            return (prev_level0 * word_bits) +
                   (word_bits - 1 - static_cast<std::size_t>(std::countl_zero(level0_words_[prev_level0])));
        }

        const std::uint64_t top_bits = (top_word_ << (word_bits - 1 - level1_index)) << 1U;
        const std::size_t prev_level1 = level1_index - 1 - static_cast<std::size_t>(std::countl_zero(top_bits));
        const std::size_t prev_level0 =
            (prev_level1 * word_bits) +
            (word_bits - 1 - static_cast<std::size_t>(std::countl_zero(level1_words_[prev_level1])));
        return (prev_level0 * word_bits) +
               (word_bits - 1 - static_cast<std::size_t>(std::countl_zero(level0_words_[prev_level0])));
    }

    // 题面约束值域 [-1e5, 1e5]、调用总数 ≤ 5e4，单值计数不超过 uint16_t 上限
    std::vector<std::uint16_t> freq_;
    std::vector<std::uint64_t> level0_words_;
    std::vector<std::uint64_t> level1_words_;
    std::uint64_t top_word_ = 0;
    std::uint32_t size_ = 0;
    mutable std::size_t median_index_ = 0;
    mutable std::uint32_t less_count_ = 0;
    mutable std::uint32_t median_count_ = 0;
    mutable std::uint32_t pending_count_ = 0;
    mutable std::uint32_t pending_less_ = 0;
    mutable std::uint64_t median_bits_ = 0;
};
