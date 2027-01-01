#include <cstddef>
#include <vector>

class Solution {
public:
    auto transpose(std::vector<std::vector<int>>& matrix) -> std::vector<std::vector<int>> {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        const std::size_t row_count = matrix.size();
        const std::size_t column_count = matrix[0].size();
        std::vector<std::vector<int>> result(column_count, std::vector<int>(row_count, 0));

        for (std::size_t row = 0; row < row_count; ++row) {
            for (std::size_t column = 0; column < column_count; ++column) {
                result[column][row] = matrix[row][column];
            }
        }

        return result;
    }
};
