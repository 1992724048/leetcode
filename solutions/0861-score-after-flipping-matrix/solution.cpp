#include <algorithm>
#include <cstddef>
#include <vector>

class Solution {
public:
    auto matrixScore(std::vector<std::vector<int>>& grid) -> int {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        const std::size_t row_count = grid.size();
        const std::size_t column_count = grid[0].size();
        for (std::size_t row = 0; row < row_count; ++row) {
            if (grid[row][0] == 1) {
                continue;
            }
            for (std::size_t column = 0; column < column_count; ++column) {
                grid[row][column] = 1 - grid[row][column];
            }
        }

        int score = 0;
        for (std::size_t column = 0; column < column_count; ++column) {
            std::size_t ones = 0;
            for (std::size_t row = 0; row < row_count; ++row) {
                ones += static_cast<std::size_t>(grid[row][column]);
            }
            const std::size_t best = std::max(ones, row_count - ones);
            score = (score * 2) + static_cast<int>(best);
        }

        return score;
    }
};
