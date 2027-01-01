#include <algorithm>
#include <array>
#include <cstddef>
#include <functional>
#include <string>
#include <utility>
#include <vector>

namespace {

constexpr std::size_t kAlphabetSize = 26;

struct SamState {
    std::array<int, kAlphabetSize> children;
    int length = 0;
    int link = -1;
    int occurrences = 0;
    int first_end = -1;

    SamState() {
        children.fill(-1);
    }
};

class SuffixAutomaton {
public:
    explicit SuffixAutomaton(const std::string& text) : states_((text.size() * 2) + 1) {
        states_[0].link = -1;
        int state_count = 1;
        int last = 0;

        for (std::size_t index = 0; index < text.size(); ++index) {
            const auto symbol = static_cast<std::size_t>(text[index] - 'a');
            const int current = state_count++;
            states_[current].length = states_[last].length + 1;
            states_[current].occurrences = 1;
            states_[current].first_end = static_cast<int>(index);

            int probe = last;
            while (probe != -1 && states_[probe].children.at(symbol) == -1) {
                states_[probe].children.at(symbol) = current;
                probe = states_[probe].link;
            }

            if (probe == -1) {
                states_[current].link = 0;
            } else {
                const int candidate = states_[probe].children.at(symbol);
                if (states_[probe].length + 1 == states_[candidate].length) {
                    states_[current].link = candidate;
                } else {
                    const int clone = state_count++;
                    states_[clone].length = states_[probe].length + 1;
                    states_[clone].children = states_[candidate].children;
                    states_[clone].link = states_[candidate].link;
                    states_[clone].first_end = states_[candidate].first_end;
                    while (probe != -1 && states_[probe].children.at(symbol) == candidate) {
                        states_[probe].children.at(symbol) = clone;
                        probe = states_[probe].link;
                    }
                    states_[candidate].link = clone;
                    states_[current].link = clone;
                }
            }

            last = current;
        }

        state_count_ = static_cast<std::size_t>(state_count);
        propagate_occurrences();
    }

    [[nodiscard]] auto longest_repeated(const std::string& text) const -> std::string {
        int best_length = 0;
        int best_end = -1;
        for (std::size_t index = 1; index < state_count_; ++index) {
            const SamState& state = states_[index];
            if (state.occurrences >= 2 && state.length > best_length) {
                best_length = state.length;
                best_end = state.first_end;
            }
        }

        if (best_length == 0) {
            return {};
        }

        const auto end = static_cast<std::size_t>(best_end);
        const auto length = static_cast<std::size_t>(best_length);
        return text.substr(end - length + 1, length);
    }

private:
    auto propagate_occurrences() -> void {
        std::vector<std::pair<int, std::size_t>> order;
        order.reserve(state_count_);
        for (std::size_t index = 0; index < state_count_; ++index) {
            order.emplace_back(states_[index].length, index);
        }
        std::ranges::sort(order, std::greater<>{});

        for (const std::pair<int, std::size_t>& entry : order) {
            const int parent = states_[entry.second].link;
            if (parent >= 0) {
                states_[static_cast<std::size_t>(parent)].occurrences += states_[entry.second].occurrences;
            }
        }
    }

    std::vector<SamState> states_;
    std::size_t state_count_ = 0;
};

}  // namespace

class Solution {
public:
    auto longestDupSubstring(std::string s) -> std::string {  // NOLINT(readability-convert-member-functions-to-static,performance-unnecessary-value-param,readability-identifier-length): LeetCode template requires a non-static member function with a by-value parameter and fixes the parameter name
        const SuffixAutomaton automaton(s);
        return automaton.longest_repeated(s);
    }
};
