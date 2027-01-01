#include <cstddef>
#include <string>
#include <vector>

class Solution {
public:
    auto minDeletionSize(std::vector<std::string>& strs) -> int {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        const std::size_t row_count = strs.size();
        const std::size_t column_count = strs.front().size();
        int deleted_columns = 0;

        for (std::size_t column = 0; column < column_count; ++column) {
            for (std::size_t row = 0; row + 1 < row_count; ++row) {
                if (strs[row][column] > strs[row + 1][column]) {
                    ++deleted_columns;
                    break;
                }
            }
        }

        return deleted_columns;
    }
};
