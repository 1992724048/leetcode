#include <cstddef>
#include <vector>

class Solution {
public:
    auto countBattleships(std::vector<std::vector<char>>& board) -> int {  // NOLINT(readability-convert-member-functions-to-static,readability-non-const-parameter): LeetCode template requires a non-static member function taking a mutable board by reference
        const auto row_count = board.size();
        const auto col_count = board[0].size();
        int ships = 0;

        for (std::size_t row = 0; row < row_count; ++row) {
            for (std::size_t col = 0; col < col_count; ++col) {
                if (board[row][col] != 'X') {
                    continue;
                }

                const bool has_ship_above = row > 0 && board[row - 1][col] == 'X';
                const bool has_ship_left = col > 0 && board[row][col - 1] == 'X';
                if (!has_ship_above && !has_ship_left) {
                    ++ships;
                }
            }
        }

        return ships;
    }
};
