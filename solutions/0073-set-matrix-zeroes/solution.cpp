#include <cstddef>
#include <vector>

class Solution {
public:
    void setZeroes(std::vector<std::vector<int>>& matrix) {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        const std::size_t row_count = matrix.size();
        const std::size_t column_count = matrix.front().size();
        bool first_row_has_zero = false;
        bool first_column_has_zero = false;

        for (std::size_t column = 0; column < column_count; ++column) {
            if (matrix.front()[column] == 0) {
                first_row_has_zero = true;
                break;
            }
        }

        for (std::size_t row = 0; row < row_count; ++row) {
            if (matrix[row].front() == 0) {
                first_column_has_zero = true;
                break;
            }
        }

        for (std::size_t row = 1; row < row_count; ++row) {
            for (std::size_t column = 1; column < column_count; ++column) {
                if (matrix[row][column] == 0) {
                    matrix[row].front() = 0;
                    matrix.front()[column] = 0;
                }
            }
        }

        for (std::size_t row = 1; row < row_count; ++row) {
            for (std::size_t column = 1; column < column_count; ++column) {
                if (matrix[row].front() == 0 || matrix.front()[column] == 0) {
                    matrix[row][column] = 0;
                }
            }
        }

        if (first_row_has_zero) {
            for (std::size_t column = 0; column < column_count; ++column) {
                matrix.front()[column] = 0;
            }
        }

        if (first_column_has_zero) {
            for (std::size_t row = 0; row < row_count; ++row) {
                matrix[row].front() = 0;
            }
        }
    }
};
