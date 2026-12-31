#include <algorithm>
#include <limits>
#include <utility>
#include <vector>

class Solution {
public:
    auto findLongestChain(std::vector<std::vector<int>>& pairs) -> int {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        std::vector<std::pair<int, int>> ordered;
        ordered.reserve(pairs.size());
        for (const std::vector<int>& pair : pairs) {
            ordered.emplace_back(pair[0], pair[1]);
        }

        std::ranges::sort(ordered, [](const std::pair<int, int>& lhs, const std::pair<int, int>& rhs) -> bool {
            return lhs.second < rhs.second;
        });

        int chain_length = 0;
        int tail = std::numeric_limits<int>::min();
        for (const auto& [left, right] : ordered) {
            if (left > tail) {
                ++chain_length;
                tail = right;
            }
        }

        return chain_length;
    }
};
