#include <cstddef>
#include <vector>

class Solution {
public:
    auto searchMatrix(std::vector<std::vector<int>>& matrix, int target) -> bool {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template fixes the non-static member signature
        if (matrix.empty() || matrix.front().empty()) {
            return false;
        }

        std::size_t row = 0;
        std::size_t column_count = matrix.front().size();

        while (row < matrix.size() && column_count > 0) {
            const int value = matrix[row][column_count - 1];
            if (value == target) {
                return true;
            }

            if (value > target) {
                --column_count;
            } else {
                ++row;
            }
        }

        return false;
    }
};
