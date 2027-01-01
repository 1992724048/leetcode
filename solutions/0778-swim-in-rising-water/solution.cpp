#include <algorithm>
#include <array>
#include <cstddef>
#include <functional>
#include <limits>
#include <queue>
#include <utility>
#include <vector>

namespace {

struct Direction {
    int row_delta;
    int column_delta;
};

}  // namespace

class Solution {
public:
    auto swimInWater(std::vector<std::vector<int>>& grid) -> int {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        const int size = static_cast<int>(grid.size());
        const int total_cells = size * size;
        constexpr std::array<Direction, 4> directions{
            Direction{.row_delta = -1, .column_delta = 0},
            Direction{.row_delta = 1, .column_delta = 0},
            Direction{.row_delta = 0, .column_delta = -1},
            Direction{.row_delta = 0, .column_delta = 1},
        };

        std::vector<int> lowest(static_cast<std::size_t>(total_cells), std::numeric_limits<int>::max());
        using QueueEntry = std::pair<int, int>;
        std::priority_queue<QueueEntry, std::vector<QueueEntry>, std::greater<>> pending;

        lowest[0] = grid[0][0];
        pending.emplace(grid[0][0], 0);

        while (!pending.empty()) {
            const QueueEntry current = pending.top();
            pending.pop();
            const int height = current.first;
            const int cell = current.second;
            if (height > lowest[static_cast<std::size_t>(cell)]) {
                continue;
            }
            if (cell == total_cells - 1) {
                return height;
            }

            const int row = cell / size;
            const int column = cell % size;
            for (const auto& [row_delta, column_delta] : directions) {
                const int next_row = row + row_delta;
                const int next_column = column + column_delta;
                if (next_row < 0 || next_row >= size || next_column < 0 || next_column >= size) {
                    continue;
                }

                const int next_cell = (next_row * size) + next_column;
                const int next_height = std::max(height, grid[static_cast<std::size_t>(next_row)][static_cast<std::size_t>(next_column)]);
                if (next_height < lowest[static_cast<std::size_t>(next_cell)]) {
                    lowest[static_cast<std::size_t>(next_cell)] = next_height;
                    pending.emplace(next_height, next_cell);
                }
            }
        }

        return -1;
    }
};
