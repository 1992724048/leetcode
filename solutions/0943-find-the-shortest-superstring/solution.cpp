#include <algorithm>
#include <cstddef>
#include <limits>
#include <string>
#include <vector>

namespace {

constexpr int infinity_length = std::numeric_limits<int>::max() / 2;

auto compute_overlap(const std::string& left, const std::string& right) -> int {  // NOLINT(bugprone-easily-swappable-parameters): parameters follow the overlap direction, the suffix is taken from left and the prefix from right
    const std::size_t max_length = std::min(left.size(), right.size());
    for (std::size_t length = max_length; length > 0; --length) {
        if (left.compare(left.size() - length, length, right, 0, length) == 0) {
            return static_cast<int>(length);
        }
    }

    return 0;
}

auto build_overlaps(const std::vector<std::string>& words) -> std::vector<std::vector<int>> {
    const std::size_t word_count = words.size();
    std::vector<std::vector<int>> overlaps(word_count, std::vector<int>(word_count, 0));

    for (std::size_t from = 0; from < word_count; ++from) {
        for (std::size_t target = 0; target < word_count; ++target) {
            if (from != target) {
                overlaps[from][target] = compute_overlap(words[from], words[target]);
            }
        }
    }

    return overlaps;
}

class SuperstringSolver {
public:
    SuperstringSolver(const std::vector<std::string>& words, const std::vector<std::vector<int>>& overlaps)
        : words_(words),
          overlaps_(overlaps),
          word_count_(static_cast<int>(words_.size())),
          state_count_(std::size_t{1} << words_.size()),
          length_(state_count_ * words_.size(), infinity_length),
          previous_(state_count_ * words_.size(), -1) {}

    auto solve() -> std::string {
        seed_single_words();
        fill_transitions();
        return assemble(reconstruct_order());
    }

private:
    [[nodiscard]] auto state_index(const std::size_t mask, const int last) const -> std::size_t {
        return (mask * static_cast<std::size_t>(word_count_)) + static_cast<std::size_t>(last);
    }

    auto seed_single_words() -> void {
        for (int index = 0; index < word_count_; ++index) {
            const std::size_t state = state_index(std::size_t{1} << static_cast<std::size_t>(index), index);
            length_[state] = static_cast<int>(words_[static_cast<std::size_t>(index)].size());
        }
    }

    auto fill_transitions() -> void {
        for (std::size_t mask = 1; mask < state_count_; ++mask) {
            for (int last = 0; last < word_count_; ++last) {
                const std::size_t last_bit = std::size_t{1} << static_cast<std::size_t>(last);
                if ((mask & last_bit) == 0) {
                    continue;
                }
                relax_from(mask, last);
            }
        }
    }

    auto relax_from(const std::size_t mask, const int last) -> void {
        const int current_length = length_[state_index(mask, last)];
        if (current_length >= infinity_length) {
            return;
        }

        for (int next = 0; next < word_count_; ++next) {
            const std::size_t next_bit = std::size_t{1} << static_cast<std::size_t>(next);
            if ((mask & next_bit) != 0) {
                continue;
            }

            const std::size_t next_mask = mask | next_bit;
            const auto last_index = static_cast<std::size_t>(last);
            const auto next_index = static_cast<std::size_t>(next);
            const int candidate_length = current_length + static_cast<int>(words_[next_index].size()) - overlaps_[last_index][next_index];
            if (candidate_length < length_[state_index(next_mask, next)]) {
                length_[state_index(next_mask, next)] = candidate_length;
                previous_[state_index(next_mask, next)] = last;
            }
        }
    }

    [[nodiscard]] auto reconstruct_order() const -> std::vector<int> {
        const std::size_t full_mask = state_count_ - 1;
        int best_last = 0;
        for (int last = 1; last < word_count_; ++last) {
            if (length_[state_index(full_mask, last)] < length_[state_index(full_mask, best_last)]) {
                best_last = last;
            }
        }

        std::vector<int> order;
        order.reserve(words_.size());
        std::size_t mask = full_mask;
        int current = best_last;
        while (current != -1) {
            order.push_back(current);
            const int prior = previous_[state_index(mask, current)];
            mask ^= std::size_t{1} << static_cast<std::size_t>(current);
            current = prior;
        }

        std::ranges::reverse(order);
        return order;
    }

    [[nodiscard]] auto assemble(const std::vector<int>& order) const -> std::string {
        std::string result = words_[static_cast<std::size_t>(order.front())];
        for (std::size_t position = 1; position < order.size(); ++position) {
            const auto from = static_cast<std::size_t>(order[position - 1]);
            const auto target = static_cast<std::size_t>(order[position]);
            const auto shared = static_cast<std::size_t>(overlaps_[from][target]);
            result.append(words_[target], shared, std::string::npos);
        }

        return result;
    }

    std::vector<std::string> words_;
    std::vector<std::vector<int>> overlaps_;
    int word_count_;
    std::size_t state_count_;
    std::vector<int> length_;
    std::vector<int> previous_;
};

}  // namespace

class Solution {
public:
    auto shortestSuperstring(std::vector<std::string>& words) -> std::string {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        if (words.empty()) {
            return "";
        }

        const std::vector<std::vector<int>> overlaps = build_overlaps(words);
        SuperstringSolver solver(words, overlaps);
        return solver.solve();
    }
};
