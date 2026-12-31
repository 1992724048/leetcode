#include <algorithm>
#include <cstddef>
#include <limits>
#include <vector>

class Solution {
public:
    auto calculateMinimumHP(std::vector<std::vector<int>>& dungeon) -> int {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        const std::size_t col_count = dungeon.front().size();
        std::vector<int> min_health(col_count + 1, std::numeric_limits<int>::max());
        min_health[col_count - 1] = 1;

        for (std::size_t row = dungeon.size(); row-- > 0;) {
            for (std::size_t col = col_count; col-- > 0;) {
                const int required = std::min(min_health[col], min_health[col + 1]) - dungeon[row][col];
                min_health[col] = std::max(1, required);
            }
        }

        return min_health[0];
    }
};
