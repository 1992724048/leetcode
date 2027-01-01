#include <algorithm>
#include <cstddef>
#include <vector>

class Solution {
public:
    auto projectionArea(std::vector<std::vector<int>>& grid) -> int {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template fixes the non-static member signature
        const std::size_t size = grid.size();
        int top_area = 0;
        int front_area = 0;
        int side_area = 0;

        for (std::size_t i = 0; i < size; ++i) {
            int row_max = 0;
            int column_max = 0;
            for (std::size_t j = 0; j < size; ++j) {
                if (grid[i][j] > 0) {
                    ++top_area;
                }
                row_max = std::max(row_max, grid[i][j]);
                column_max = std::max(column_max, grid[j][i]);
            }

            front_area += row_max;
            side_area += column_max;
        }

        return top_area + front_area + side_area;
    }
};
