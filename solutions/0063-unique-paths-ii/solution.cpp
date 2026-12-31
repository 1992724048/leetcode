#include <cstddef>
#include <vector>

class Solution {
public:
    auto uniquePathsWithObstacles(std::vector<std::vector<int>>& obstacleGrid) -> int {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        const std::size_t row_count = obstacleGrid.size();
        const std::size_t column_count = obstacleGrid.front().size();
        std::vector<int> paths(column_count, 0);

        for (std::size_t row = 0; row < row_count; ++row) {
            for (std::size_t column = 0; column < column_count; ++column) {
                if (obstacleGrid.at(row).at(column) == 1) {
                    paths.at(column) = 0;
                    continue;
                }

                if (row == 0 && column == 0) {
                    paths.at(column) = 1;
                    continue;
                }

                const int from_above = paths.at(column);
                const int from_left = column > 0 ? paths.at(column - 1) : 0;
                paths.at(column) = from_above + from_left;
            }
        }

        return paths.back();
    }
};
