#include <algorithm>
#include <cstddef>
#include <unordered_map>
#include <vector>

class Solution {
public:
    auto totalFruit(std::vector<int>& fruits) -> int {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        std::unordered_map<int, int> counts;
        std::size_t left = 0;
        int best = 0;

        for (std::size_t right = 0; right < fruits.size(); ++right) {
            ++counts[fruits[right]];

            while (counts.size() > 2) {
                const auto match = counts.find(fruits[left]);
                --match->second;
                if (match->second == 0) {
                    counts.erase(match);
                }
                ++left;
            }

            best = std::max(best, static_cast<int>(right - left + 1));
        }

        return best;
    }
};
