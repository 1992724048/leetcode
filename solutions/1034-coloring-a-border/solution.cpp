#include <array>
#include <cstddef>
#include <utility>
#include <vector>

class Solution {
public:
    auto colorBorder(std::vector<std::vector<int>>& grid, int row, int col, int color) -> std::vector<std::vector<int>> {  // NOLINT(readability-convert-member-functions-to-static,bugprone-easily-swappable-parameters): LeetCode template requires a non-static member function and fixes the parameter order
        constexpr std::array<std::pair<int, int>, 4> directions{{{0, 1}, {0, -1}, {1, 0}, {-1, 0}}};
        const int rows = static_cast<int>(grid.size());
        const int cols = static_cast<int>(grid[0].size());
        const int origin_color = grid[static_cast<std::size_t>(row)][static_cast<std::size_t>(col)];

        std::vector<std::vector<bool>> visited(static_cast<std::size_t>(rows), std::vector<bool>(static_cast<std::size_t>(cols), false));
        std::vector<std::pair<int, int>> pending;
        std::vector<std::pair<int, int>> border;
        pending.emplace_back(row, col);
        visited[static_cast<std::size_t>(row)][static_cast<std::size_t>(col)] = true;

        while (!pending.empty()) {
            const auto [current_row, current_col] = pending.back();
            pending.pop_back();

            const bool on_edge = current_row == 0 || current_row == rows - 1 || current_col == 0 || current_col == cols - 1;
            bool touches_other = false;
            for (const auto& [delta_row, delta_col] : directions) {
                const int next_row = current_row + delta_row;
                const int next_col = current_col + delta_col;
                if (next_row < 0 || next_row >= rows || next_col < 0 || next_col >= cols) {
                    continue;
                }
                if (grid[static_cast<std::size_t>(next_row)][static_cast<std::size_t>(next_col)] != origin_color) {
                    touches_other = true;
                    continue;
                }
                if (!visited[static_cast<std::size_t>(next_row)][static_cast<std::size_t>(next_col)]) {
                    visited[static_cast<std::size_t>(next_row)][static_cast<std::size_t>(next_col)] = true;
                    pending.emplace_back(next_row, next_col);
                }
            }

            if (on_edge || touches_other) {
                border.emplace_back(current_row, current_col);
            }
        }

        for (const auto& [border_row, border_col] : border) {
            grid[static_cast<std::size_t>(border_row)][static_cast<std::size_t>(border_col)] = color;
        }

        return grid;
    }
};
