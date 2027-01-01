#include <cstddef>
#include <vector>

class Solution {
public:
    auto isToeplitzMatrix(std::vector<std::vector<int>>& matrix) -> bool {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        const std::size_t row_count = matrix.size();
        const std::size_t column_count = matrix[0].size();
        for (std::size_t row = 1; row < row_count; ++row) {
            for (std::size_t col = 1; col < column_count; ++col) {
                if (matrix[row][col] != matrix[row - 1][col - 1]) {
                    return false;
                }
            }
        }
        return true;
    }
};
