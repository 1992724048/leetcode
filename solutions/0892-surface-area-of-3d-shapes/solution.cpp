#include <algorithm>
#include <cstddef>
#include <vector>

class Solution {
public:
    auto surfaceArea(std::vector<std::vector<int>>& grid) -> int {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template fixes the non-static member signature
        const std::size_t size = grid.size();
        int total = 0;

        for (std::size_t i = 0; i < size; ++i) {
            for (std::size_t j = 0; j < size; ++j) {
                const int height = grid[i][j];
                if (height == 0) {
                    continue;
                }

                total += 2 + (4 * height);
                if (i > 0) {
                    total -= 2 * std::min(height, grid[i - 1][j]);
                }
                if (j > 0) {
                    total -= 2 * std::min(height, grid[i][j - 1]);
                }
            }
        }

        return total;
    }
};
