#include <array>
#include <cstddef>
#include <utility>
#include <vector>

class Solution {
public:
    auto numRookCaptures(std::vector<std::vector<char>>& board) -> int {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        constexpr int board_size = 8;
        constexpr std::array<std::pair<int, int>, 4> directions{{{0, 1}, {0, -1}, {1, 0}, {-1, 0}}};

        int rook_row = 0;
        int rook_col = 0;
        for (int row = 0; row < board_size; ++row) {
            for (int col = 0; col < board_size; ++col) {
                if (board[static_cast<std::size_t>(row)][static_cast<std::size_t>(col)] == 'R') {
                    rook_row = row;
                    rook_col = col;
                }
            }
        }

        int captures = 0;
        for (const auto& [row_delta, col_delta] : directions) {
            int row = rook_row + row_delta;
            int col = rook_col + col_delta;

            while (row >= 0 && row < board_size && col >= 0 && col < board_size) {
                const char cell = board[static_cast<std::size_t>(row)][static_cast<std::size_t>(col)];
                if (cell == 'p') {
                    ++captures;
                    break;
                }
                if (cell != '.') {
                    break;
                }
                row += row_delta;
                col += col_delta;
            }
        }

        return captures;
    }
};
