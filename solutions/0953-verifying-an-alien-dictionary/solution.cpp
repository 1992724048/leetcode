#include <algorithm>
#include <cstddef>
#include <string>
#include <vector>

namespace {

constexpr std::size_t alphabet_size = 26;

}  // namespace

class Solution {
public:
    auto isAlienSorted(std::vector<std::string>& words, std::string order) -> bool {  // NOLINT(readability-convert-member-functions-to-static,performance-unnecessary-value-param): LeetCode template requires a non-static member function with by-value parameters
        std::vector<int> rank(alphabet_size, 0);
        for (std::size_t index = 0; index < order.size(); ++index) {
            rank[static_cast<std::size_t>(order[index] - 'a')] = static_cast<int>(index);
        }

        for (std::size_t index = 0; index + 1 < words.size(); ++index) {
            if (!is_ordered_pair(words[index], words[index + 1], rank)) {
                return false;
            }
        }

        return true;
    }

private:
    static auto is_ordered_pair(const std::string& current, const std::string& next, const std::vector<int>& rank) -> bool {  // NOLINT(bugprone-easily-swappable-parameters): parameters follow reading order, the current word comes before the next word
        const std::size_t shared_length = std::min(current.size(), next.size());
        std::size_t position = 0;
        while (position < shared_length && current[position] == next[position]) {
            ++position;
        }

        if (position == shared_length) {
            return current.size() <= next.size();
        }

        const auto current_rank = static_cast<std::size_t>(rank[static_cast<std::size_t>(current[position] - 'a')]);
        const auto next_rank = static_cast<std::size_t>(rank[static_cast<std::size_t>(next[position] - 'a')]);
        return current_rank <= next_rank;
    }
};
