#include <algorithm>
#include <cstddef>
#include <vector>

class Solution {
public:
    auto minPathSum(std::vector<std::vector<int>>& grid) -> int {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        const std::size_t row_count = grid.size();
        const std::size_t column_count = grid.front().size();
        std::vector<int> costs(column_count, 0);

        for (std::size_t row = 0; row < row_count; ++row) {
            for (std::size_t column = 0; column < column_count; ++column) {
                const int cell_cost = grid.at(row).at(column);
                if (row == 0 && column == 0) {
                    costs.at(column) = cell_cost;
                } else if (row == 0) {
                    costs.at(column) = costs.at(column - 1) + cell_cost;
                } else if (column == 0) {
                    costs.at(column) += cell_cost;
                } else {
                    costs.at(column) = std::min(costs.at(column), costs.at(column - 1)) + cell_cost;
                }
            }
        }

        return costs.back();
    }
};
