#include <cstddef>
#include <vector>

class Solution {
public:
    auto searchMatrix(std::vector<std::vector<int>>& matrix, int target) -> bool {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        const std::size_t column_count = matrix.front().size();
        std::size_t left = 0;
        std::size_t right = matrix.size() * column_count;

        while (left < right) {
            const std::size_t middle = left + ((right - left) / 2);
            const int value = matrix[middle / column_count][middle % column_count];

            if (value == target) {
                return true;
            }

            if (value < target) {
                left = middle + 1;
            } else {
                right = middle;
            }
        }

        return false;
    }
};
