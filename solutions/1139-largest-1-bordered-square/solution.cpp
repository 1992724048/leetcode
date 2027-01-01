#include <algorithm>
#include <cstddef>
#include <vector>

class Solution {
public:
    auto largest1BorderedSquare(std::vector<std::vector<int>>& grid) -> int {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        const std::size_t row_count = grid.size();
        const std::size_t column_count = grid[0].size();
        std::vector<std::vector<int>> up_runs(row_count, std::vector<int>(column_count, 0));
        std::vector<std::vector<int>> left_runs(row_count, std::vector<int>(column_count, 0));

        for (std::size_t row = 0; row < row_count; ++row) {
            for (std::size_t column = 0; column < column_count; ++column) {
                if (grid[row][column] == 0) {
                    continue;
                }
                const int above = row > 0 ? up_runs[row - 1][column] : 0;
                const int beside = column > 0 ? left_runs[row][column - 1] : 0;
                up_runs[row][column] = above + 1;
                left_runs[row][column] = beside + 1;
            }
        }

        int best = 0;
        for (std::size_t row = 0; row < row_count; ++row) {
            for (std::size_t column = 0; column < column_count; ++column) {
                const int limit = std::min(up_runs[row][column], left_runs[row][column]);
                for (int side = limit; side > best; --side) {
                    const std::size_t corner_row = row - static_cast<std::size_t>(side - 1);
                    const std::size_t corner_column = column - static_cast<std::size_t>(side - 1);
                    if (left_runs[corner_row][column] >= side && up_runs[row][corner_column] >= side) {
                        best = side;
                        break;
                    }
                }
            }
        }

        return best * best;
    }
};
