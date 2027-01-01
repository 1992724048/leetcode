#include <array>
#include <cstddef>
#include <queue>
#include <utility>
#include <vector>

class Solution {
public:
    auto orangesRotting(std::vector<std::vector<int>>& grid) -> int {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        constexpr std::array<std::pair<int, int>, 4> directions{{{0, 1}, {0, -1}, {1, 0}, {-1, 0}}};
        const int row_count = static_cast<int>(grid.size());
        const int col_count = static_cast<int>(grid[0].size());

        std::queue<std::pair<int, int>> rotten;
        int fresh_count = 0;
        for (int row = 0; row < row_count; ++row) {
            for (int col = 0; col < col_count; ++col) {
                if (grid[static_cast<std::size_t>(row)][static_cast<std::size_t>(col)] == 2) {
                    rotten.emplace(row, col);
                } else if (grid[static_cast<std::size_t>(row)][static_cast<std::size_t>(col)] == 1) {
                    ++fresh_count;
                }
            }
        }

        int minutes = 0;
        while (!rotten.empty() && fresh_count > 0) {
            const std::size_t level_size = rotten.size();
            for (std::size_t index = 0; index < level_size; ++index) {
                const auto [row, col] = rotten.front();
                rotten.pop();

                for (const auto& [row_delta, col_delta] : directions) {
                    const int next_row = row + row_delta;
                    const int next_col = col + col_delta;
                    if (next_row < 0 || next_row >= row_count || next_col < 0 || next_col >= col_count) {
                        continue;
                    }
                    if (grid[static_cast<std::size_t>(next_row)][static_cast<std::size_t>(next_col)] != 1) {
                        continue;
                    }
                    grid[static_cast<std::size_t>(next_row)][static_cast<std::size_t>(next_col)] = 2;
                    --fresh_count;
                    rotten.emplace(next_row, next_col);
                }
            }
            ++minutes;
        }

        if (fresh_count != 0) {
            return -1;
        }
        return minutes;
    }
};
