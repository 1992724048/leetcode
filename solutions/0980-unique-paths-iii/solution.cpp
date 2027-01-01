#include <array>
#include <cstddef>
#include <utility>
#include <vector>

class Solution {
public:
    auto uniquePathsIII(std::vector<std::vector<int>>& grid) -> int {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        const int rows = static_cast<int>(grid.size());
        const int cols = static_cast<int>(grid[0].size());
        int start_row = 0;
        int start_col = 0;
        int walkable = 0;

        for (int row = 0; row < rows; ++row) {
            for (int col = 0; col < cols; ++col) {
                const int cell = grid[static_cast<std::size_t>(row)][static_cast<std::size_t>(col)];
                if (cell == -1) {
                    continue;
                }

                ++walkable;
                if (cell == 1) {
                    start_row = row;
                    start_col = col;
                }
            }
        }

        const std::array<std::pair<int, int>, 4> directions = {{{1, 0}, {-1, 0}, {0, 1}, {0, -1}}};
        auto dfs = [&](auto&& self, int row, int col, int remaining) -> int {  // NOLINT(bugprone-easily-swappable-parameters): (row, col) is the ordered grid coordinate and remaining is the unvisited cell count
            if (grid[static_cast<std::size_t>(row)][static_cast<std::size_t>(col)] == 2) {
                return remaining == 0 ? 1 : 0;
            }

            const int saved = grid[static_cast<std::size_t>(row)][static_cast<std::size_t>(col)];
            grid[static_cast<std::size_t>(row)][static_cast<std::size_t>(col)] = -1;

            int paths = 0;
            for (const auto& [row_step, col_step] : directions) {
                const int next_row = row + row_step;
                const int next_col = col + col_step;
                if (next_row < 0 || next_row >= rows || next_col < 0 || next_col >= cols) {
                    continue;
                }

                if (grid[static_cast<std::size_t>(next_row)][static_cast<std::size_t>(next_col)] == -1) {
                    continue;
                }

                paths += self(self, next_row, next_col, remaining - 1);
            }

            grid[static_cast<std::size_t>(row)][static_cast<std::size_t>(col)] = saved;
            return paths;
        };

        return dfs(dfs, start_row, start_col, walkable - 1);
    }
};
