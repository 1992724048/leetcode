#include <algorithm>
#include <bit>
#include <cstddef>
#include <cstdint>
#include <functional>
#include <limits>
#include <queue>
#include <utility>
#include <vector>

namespace {

constexpr unsigned radix_bits = 10;
constexpr std::size_t radix_size = std::size_t{1} << radix_bits;
constexpr std::uint64_t radix_mask = radix_size - 1;
constexpr unsigned radix_passes = 3;
constexpr std::uint32_t radix_capital_limit = std::uint32_t{1} << 30U;

constexpr std::size_t profit_bucket_limit = 10000;
constexpr std::size_t key_word_bits = 32;
constexpr std::size_t queue_word_bits = 64;

auto project_capital(std::uint64_t key) -> std::int32_t {
    return static_cast<std::int32_t>(static_cast<std::uint32_t>(key >> key_word_bits));
}

auto project_profit(std::uint64_t key) -> int {
    return static_cast<int>(static_cast<std::uint32_t>(key));
}

void radix_sort_by_capital(std::vector<std::uint64_t>& keys) {
    const std::size_t count = keys.size();
    std::vector<std::uint64_t> buffer(count);
    std::vector<std::size_t> offsets(radix_size);

    std::uint64_t* source = keys.data();
    std::uint64_t* target = buffer.data();
    for (unsigned pass = 0; pass < radix_passes; ++pass) {
        const std::size_t shift = key_word_bits + (static_cast<std::size_t>(pass) * radix_bits);
        std::ranges::fill(offsets, 0);

        for (std::size_t index = 0; index < count; ++index) {
            const auto digit = static_cast<unsigned>((source[index] >> shift) & radix_mask);
            offsets[digit] += 1;
        }

        std::size_t total = 0;
        for (std::size_t digit = 0; digit < radix_size; ++digit) {
            const std::size_t bucket = offsets[digit];
            offsets[digit] = total;
            total += bucket;
        }

        for (std::size_t index = 0; index < count; ++index) {
            const std::uint64_t key = source[index];
            const auto digit = static_cast<unsigned>((key >> shift) & radix_mask);
            target[offsets[digit]] = key;
            offsets[digit] += 1;
        }

        std::swap(source, target);
    }

    if (source != keys.data()) {
        keys.swap(buffer);
    }
}

class ProfitQueue {
public:
    ProfitQueue() : counts_(bucket_count), words_(word_count), summary_(summary_count) {}

    void push(int profit) {
        const auto bucket = static_cast<std::size_t>(profit);
        ++counts_[bucket];

        const std::size_t word = bucket / queue_word_bits;
        words_[word] |= std::uint64_t{1} << (bucket % queue_word_bits);
        summary_[word / queue_word_bits] |= std::uint64_t{1} << (word % queue_word_bits);
        ++size_;
    }

    auto pop_max() -> int {
        std::size_t summary_index = summary_.size() - 1;
        while (summary_[summary_index] == 0) {
            --summary_index;
        }

        const std::size_t summary_bit = static_cast<std::size_t>(std::bit_width(summary_[summary_index])) - 1;
        const std::size_t word = (summary_index * queue_word_bits) + summary_bit;
        const std::size_t word_bit = static_cast<std::size_t>(std::bit_width(words_[word])) - 1;
        const std::size_t bucket = (word * queue_word_bits) + word_bit;

        --counts_[bucket];
        --size_;
        if (counts_[bucket] == 0) {
            words_[word] &= ~(std::uint64_t{1} << (bucket % queue_word_bits));
            if (words_[word] == 0) {
                summary_[summary_index] &= ~(std::uint64_t{1} << summary_bit);
            }
        }

        return static_cast<int>(bucket);
    }

    [[nodiscard]] auto empty() const -> bool {
        return size_ == 0;
    }

private:
    static constexpr std::size_t bucket_count = profit_bucket_limit + 1;
    static constexpr std::size_t word_count = (bucket_count + queue_word_bits - 1) / queue_word_bits;
    static constexpr std::size_t summary_count = (word_count + queue_word_bits - 1) / queue_word_bits;

    std::vector<std::uint32_t> counts_;
    std::vector<std::uint64_t> words_;
    std::vector<std::uint64_t> summary_;
    std::size_t size_ = 0;
};

class HeapProfitQueue {
public:
    explicit HeapProfitQueue(std::size_t capacity) : heap_(std::less<int>{}, make_storage(capacity)) {}

    void push(int profit) {
        heap_.push(profit);
    }

    auto pop_max() -> int {
        const int top = heap_.top();
        heap_.pop();
        return top;
    }

    [[nodiscard]] auto empty() const -> bool {
        return heap_.empty();
    }

private:
    static auto make_storage(std::size_t capacity) -> std::vector<int> {
        std::vector<int> storage;
        storage.reserve(capacity);
        return storage;
    }

    std::priority_queue<int, std::vector<int>> heap_;
};

template <typename ProfitQueueType>
auto simulate_ipo(int project_limit, ProfitQueueType& affordable_profits, std::int64_t wallet, const std::vector<std::uint64_t>& projects) -> std::int64_t {
    const std::size_t project_count = projects.size();
    std::size_t next_project = 0;

    for (int round = 0; round < project_limit; ++round) {
        while (next_project < project_count && project_capital(projects[next_project]) <= wallet) {
            affordable_profits.push(project_profit(projects[next_project]));
            ++next_project;
        }

        if (affordable_profits.empty()) {
            break;
        }

        wallet += affordable_profits.pop_max();
    }

    return wallet;
}

}  // namespace

class Solution {
public:
    auto findMaximizedCapital(int project_limit, int initial_capital, std::vector<int>& profits, std::vector<int>& capital) -> int {  // NOLINT(readability-convert-member-functions-to-static,readability-non-const-parameter,bugprone-easily-swappable-parameters): LeetCode template fixes the signature and parameter order
        const std::size_t project_count = profits.size();
        if (project_limit <= 0 || project_count == 0) {
            return initial_capital;
        }

        std::vector<std::uint64_t> projects(project_count);
        int min_capital = std::numeric_limits<int>::max();
        int max_capital = std::numeric_limits<int>::min();
        int min_profit = std::numeric_limits<int>::max();
        int max_profit = std::numeric_limits<int>::min();
        for (std::size_t index = 0; index < project_count; ++index) {
            const int project_cap = capital[index];
            const int project_gain = profits[index];
            projects[index] = (static_cast<std::uint64_t>(static_cast<std::uint32_t>(project_cap)) << key_word_bits) | static_cast<std::uint32_t>(project_gain);
            min_capital = std::min(min_capital, project_cap);
            max_capital = std::max(max_capital, project_cap);
            min_profit = std::min(min_profit, project_gain);
            max_profit = std::max(max_profit, project_gain);
        }

        if (min_capital > initial_capital) {
            return initial_capital;
        }

        if (min_capital >= 0 && std::cmp_less(max_capital, radix_capital_limit)) {
            radix_sort_by_capital(projects);
        } else {
            std::ranges::sort(projects, [](std::uint64_t lhs, std::uint64_t rhs) -> bool {
                return project_capital(lhs) < project_capital(rhs);
            });
        }

        std::int64_t wallet = initial_capital;
        const bool non_negative_profits = min_profit >= 0;

        if (non_negative_profits && std::cmp_greater_equal(project_limit, project_count)) {
            for (const std::uint64_t project : projects) {
                if (project_capital(project) > wallet) {
                    break;
                }
                wallet += project_profit(project);
            }
            return static_cast<int>(wallet);
        }

        if (non_negative_profits && std::cmp_less_equal(max_profit, profit_bucket_limit)) {
            ProfitQueue affordable_profits;
            wallet = simulate_ipo(project_limit, affordable_profits, wallet, projects);
            return static_cast<int>(wallet);
        }

        HeapProfitQueue affordable_profits(project_count);
        wallet = simulate_ipo(project_limit, affordable_profits, wallet, projects);
        return static_cast<int>(wallet);
    }
};
