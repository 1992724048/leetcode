#include <algorithm>
#include <cstddef>
#include <vector>

class Solution {
public:
    auto findDiagonalOrder(std::vector<std::vector<int>>& mat) -> std::vector<int> {  // NOLINT(readability-convert-member-functions-to-static,readability-non-const-parameter): LeetCode template fixes the signature
        const int row_count = static_cast<int>(mat.size());
        const int column_count = static_cast<int>(mat.front().size());

        std::vector<int> order;
        order.reserve(mat.size() * mat.front().size());

        for (int diagonal = 0; diagonal < row_count + column_count - 1; ++diagonal) {
            const bool upward = diagonal % 2 == 0;
            const int low_row = std::max(0, diagonal - (column_count - 1));
            const int high_row = std::min(row_count - 1, diagonal);
            const int first_row = upward ? high_row : low_row;
            const int past_last_row = upward ? low_row - 1 : high_row + 1;
            const int row_step = upward ? -1 : 1;

            for (int row = first_row; row != past_last_row; row += row_step) {
                const int column = diagonal - row;
                order.push_back(mat.at(static_cast<std::size_t>(row)).at(static_cast<std::size_t>(column)));
            }
        }

        return order;
    }
};
