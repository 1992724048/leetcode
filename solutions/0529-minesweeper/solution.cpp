#include <cstddef>
#include <queue>
#include <utility>
#include <vector>

class Solution {
public:
    auto updateBoard(std::vector<std::vector<char>>& board, std::vector<int>& click) -> std::vector<std::vector<char>> {  // NOLINT(readability-convert-member-functions-to-static,readability-non-const-parameter): LeetCode template requires a non-static member function taking a mutable vector reference
        const int rows = static_cast<int>(board.size());
        const int cols = static_cast<int>(board.front().size());
        const int start_row = click.at(0);
        const int start_col = click.at(1);

        char& clicked_cell = board.at(static_cast<std::size_t>(start_row)).at(static_cast<std::size_t>(start_col));
        if (clicked_cell == 'M') {
            clicked_cell = 'X';
            return board;
        }

        std::queue<std::pair<int, int>> pending;
        pending.emplace(start_row, start_col);
        while (!pending.empty()) {
            const auto [row, col] = pending.front();
            pending.pop();

            char& cell = board.at(static_cast<std::size_t>(row)).at(static_cast<std::size_t>(col));
            if (cell != 'E') {
                continue;
            }

            int adjacent_mines = 0;
            std::vector<std::pair<int, int>> adjacent_empties;
            for (int row_delta = -1; row_delta <= 1; ++row_delta) {
                for (int col_delta = -1; col_delta <= 1; ++col_delta) {
                    const bool is_self = row_delta == 0 && col_delta == 0;
                    const int next_row = row + row_delta;
                    const int next_col = col + col_delta;
                    const bool outside = next_row < 0 || next_row >= rows || next_col < 0 || next_col >= cols;
                    if (is_self || outside) {
                        continue;
                    }

                    const char neighbor = board.at(static_cast<std::size_t>(next_row)).at(static_cast<std::size_t>(next_col));
                    if (neighbor == 'M') {
                        ++adjacent_mines;
                    } else if (neighbor == 'E') {
                        adjacent_empties.emplace_back(next_row, next_col);
                    }
                }
            }

            if (adjacent_mines > 0) {
                cell = static_cast<char>('0' + adjacent_mines);
                continue;
            }

            cell = 'B';
            for (const auto& [next_row, next_col] : adjacent_empties) {
                pending.emplace(next_row, next_col);
            }
        }

        return board;
    }
};
