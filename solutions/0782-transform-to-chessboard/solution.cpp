#include <algorithm>
#include <cstddef>
#include <vector>

namespace {

auto minimum_axis_swaps(const std::vector<int>& is_type_a, std::size_t length) -> int {
    std::size_t total_a = 0;
    std::size_t even_a = 0;
    for (std::size_t index = 0; index < length; ++index) {
        if (is_type_a[index] == 0) {
            continue;
        }
        ++total_a;
        if (index % 2 == 0) {
            ++even_a;
        }
    }
    const std::size_t odd_a = total_a - even_a;

    if (length % 2 == 0) {
        if (total_a != length / 2) {
            return -1;
        }
        return static_cast<int>(std::min(even_a, odd_a));
    }
    if (total_a == (length + 1) / 2) {
        return static_cast<int>(odd_a);
    }
    if (total_a == (length - 1) / 2) {
        return static_cast<int>(even_a);
    }

    return -1;
}

}  // namespace

class Solution {
public:
    auto movesToChessboard(std::vector<std::vector<int>>& board) -> int {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        const std::size_t length = board.size();
        const int corner = board[0][0];
        for (std::size_t row = 0; row < length; ++row) {
            for (std::size_t column = 0; column < length; ++column) {
                const bool row_differs = board[row][0] != corner;
                const bool column_differs = board[0][column] != corner;
                const int expected = row_differs != column_differs ? 1 - corner : corner;
                if (board[row][column] != expected) {
                    return -1;
                }
            }
        }

        std::vector<int> row_types(length, 0);
        std::vector<int> column_types(length, 0);
        for (std::size_t index = 0; index < length; ++index) {
            row_types[index] = board[index][0] == corner ? 1 : 0;
            column_types[index] = board[0][index] == corner ? 1 : 0;
        }

        const int row_swaps = minimum_axis_swaps(row_types, length);
        const int column_swaps = minimum_axis_swaps(column_types, length);
        if (row_swaps < 0 || column_swaps < 0) {
            return -1;
        }

        return row_swaps + column_swaps;
    }
};
