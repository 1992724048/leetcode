#include <cstddef>
#include <vector>

class Solution {
public:
    auto searchMatrix(std::vector<std::vector<int>>& matrix, int target) -> bool {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template fixes the non-static member signature
        if (matrix.empty() || matrix.front().empty()) {
            return false;
        }

        const std::size_t row_count = matrix.size();
        const std::size_t column_count = matrix.front().size();
        if (target < matrix.front().front() || target > matrix.back()[column_count - 1]) {
            return false;
        }

        std::size_t row = row_count - 1;
        std::size_t column = 0;
        const int* row_data = matrix[row].data();
        while (true) {
            const int value = row_data[column];
            if (value == target) {
                return true;
            }

            if (value > target) {
                if (row == 0) {
                    return false;
                }
                --row;
                row_data = matrix[row].data();
            } else {
                if (column + 1 == column_count) {
                    return false;
                }
                ++column;
            }
        }
    }
};
