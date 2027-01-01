#include <cstddef>
#include <string>
#include <vector>

class Solution {
public:
    auto minDeletionSize(std::vector<std::string>& strs) -> int {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        const std::size_t row_count = strs.size();
        const std::size_t column_count = strs.front().size();
        std::vector<bool> ordered(row_count - 1, false);
        int deleted_columns = 0;

        for (std::size_t column = 0; column < column_count; ++column) {
            if (requires_deletion(strs, ordered, column)) {
                ++deleted_columns;
                continue;
            }

            for (std::size_t row = 0; row + 1 < row_count; ++row) {
                if (strs[row][column] < strs[row + 1][column]) {
                    ordered[row] = true;
                }
            }
        }

        return deleted_columns;
    }

private:
    static auto requires_deletion(const std::vector<std::string>& strs, const std::vector<bool>& ordered, const std::size_t column) -> bool {
        for (std::size_t row = 0; row + 1 < strs.size(); ++row) {
            if (!ordered[row] && strs[row][column] > strs[row + 1][column]) {
                return true;
            }
        }

        return false;
    }
};
