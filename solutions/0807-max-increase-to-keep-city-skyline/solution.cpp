#include <algorithm>
#include <cstddef>
#include <vector>

class Solution {
public:
    auto maxIncreaseKeepingSkyline(std::vector<std::vector<int>>& grid) -> int {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        const std::size_t side = grid.size();
        std::vector<int> row_maximum(side, 0);
        std::vector<int> column_maximum(side, 0);

        for (std::size_t row = 0; row < side; ++row) {
            for (std::size_t column = 0; column < side; ++column) {
                row_maximum[row] = std::max(row_maximum[row], grid[row][column]);
                column_maximum[column] = std::max(column_maximum[column], grid[row][column]);
            }
        }

        int total_increase = 0;
        for (std::size_t row = 0; row < side; ++row) {
            for (std::size_t column = 0; column < side; ++column) {
                const int allowed = std::min(row_maximum[row], column_maximum[column]);
                total_increase += allowed - grid[row][column];
            }
        }

        return total_increase;
    }
};
