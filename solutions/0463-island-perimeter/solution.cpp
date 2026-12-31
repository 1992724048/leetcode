#include <cstddef>
#include <vector>

class Solution {
public:
    auto islandPerimeter(std::vector<std::vector<int>>& grid) -> int {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        int perimeter = 0;
        const std::size_t rows = grid.size();
        const std::size_t cols = grid.front().size();

        for (std::size_t row = 0; row < rows; ++row) {
            for (std::size_t col = 0; col < cols; ++col) {
                if (grid[row][col] == 0) {
                    continue;
                }

                perimeter += 4;
                if (row > 0 && grid[row - 1][col] == 1) {
                    perimeter -= 2;
                }
                if (col > 0 && grid[row][col - 1] == 1) {
                    perimeter -= 2;
                }
            }
        }

        return perimeter;
    }
};
