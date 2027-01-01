#include <algorithm>
#include <cstddef>
#include <vector>

class Solution {
public:
    auto numEquivDominoPairs(std::vector<std::vector<int>>& dominoes) -> int {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        constexpr int max_value = 9;
        constexpr int side_count = max_value + 1;
        constexpr std::size_t key_count = static_cast<std::size_t>(side_count) * static_cast<std::size_t>(side_count);
        std::vector<int> counts(key_count, 0);

        int pairs = 0;
        for (const std::vector<int>& domino : dominoes) {
            const int first = std::min(domino[0], domino[1]);
            const int second = std::max(domino[0], domino[1]);
            const int key = (first * side_count) + second;
            int& count = counts[static_cast<std::size_t>(key)];
            pairs += count;
            ++count;
        }

        return pairs;
    }
};
