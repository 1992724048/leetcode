#include <algorithm>
#include <array>
#include <cstddef>
#include <functional>
#include <queue>
#include <tuple>
#include <utility>
#include <vector>

class Solution {
public:
    auto trapRainWater(std::vector<std::vector<int>>& heightMap) -> int {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template fixes the non-static member signature
        const auto row_count = heightMap.size();
        const auto col_count = heightMap[0].size();
        if (row_count < 3 || col_count < 3) {
            return 0;
        }

        const auto row_total = static_cast<int>(row_count);
        const auto col_total = static_cast<int>(col_count);

        std::vector<std::vector<bool>> visited(row_count, std::vector<bool>(col_count, false));
        std::priority_queue<std::tuple<int, int, int>, std::vector<std::tuple<int, int, int>>, std::greater<>> frontier;

        for (int col = 0; col < col_total; ++col) {
            frontier.emplace(heightMap[0][col], 0, col);
            frontier.emplace(heightMap[row_total - 1][col], row_total - 1, col);
            visited[0][col] = true;
            visited[row_total - 1][col] = true;
        }
        for (int row = 0; row < row_total; ++row) {
            frontier.emplace(heightMap[row][0], row, 0);
            frontier.emplace(heightMap[row][col_total - 1], row, col_total - 1);
            visited[row][0] = true;
            visited[row][col_total - 1] = true;
        }

        constexpr std::array<std::pair<int, int>, 4> directions = {
            std::pair{-1, 0},
            std::pair{1, 0},
            std::pair{0, -1},
            std::pair{0, 1},
        };

        int trapped = 0;
        while (!frontier.empty()) {
            const auto [level, row, col] = frontier.top();
            frontier.pop();

            for (const auto& [row_offset, col_offset] : directions) {
                const auto next_row = row + row_offset;
                const auto next_col = col + col_offset;
                if (next_row < 0 || next_row >= row_total || next_col < 0 || next_col >= col_total) {
                    continue;
                }
                if (visited[next_row][next_col]) {
                    continue;
                }

                visited[next_row][next_col] = true;
                const auto next_height = heightMap[next_row][next_col];
                if (next_height < level) {
                    trapped += level - next_height;
                }
                frontier.emplace(std::max(level, next_height), next_row, next_col);
            }
        }

        return trapped;
    }
};
