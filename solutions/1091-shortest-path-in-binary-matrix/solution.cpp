#include <cstddef>
#include <queue>
#include <utility>
#include <vector>

namespace {

auto try_visit(std::vector<std::vector<int>>& grid, std::queue<std::pair<int, int>>& frontier, int row, int col) -> void {  // NOLINT(bugprone-easily-swappable-parameters): row and column coordinates are paired in fixed order
    const int size = static_cast<int>(grid.size());
    if (row < 0 || row >= size || col < 0 || col >= size) {
        return;
    }
    const auto row_index = static_cast<std::size_t>(row);
    const auto col_index = static_cast<std::size_t>(col);
    if (grid[row_index][col_index] != 0) {
        return;
    }
    grid[row_index][col_index] = 1;
    frontier.emplace(row, col);
}

}  // namespace

class Solution {
public:
    auto shortestPathBinaryMatrix(std::vector<std::vector<int>>& grid) -> int {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        const int size = static_cast<int>(grid.size());
        const auto last = static_cast<std::size_t>(size - 1);
        if (grid[0][0] == 1 || grid[last][last] == 1) {
            return -1;
        }

        std::queue<std::pair<int, int>> frontier;
        grid[0][0] = 1;
        frontier.emplace(0, 0);
        int distance = 0;
        while (!frontier.empty()) {
            ++distance;
            const std::size_t level_size = frontier.size();
            for (std::size_t step = 0; step < level_size; ++step) {
                const auto [row, col] = frontier.front();
                frontier.pop();
                if (row == size - 1 && col == size - 1) {
                    return distance;
                }

                for (int row_offset = -1; row_offset <= 1; ++row_offset) {
                    for (int col_offset = -1; col_offset <= 1; ++col_offset) {
                        if (row_offset == 0 && col_offset == 0) {
                            continue;
                        }
                        try_visit(grid, frontier, row + row_offset, col + col_offset);
                    }
                }
            }
        }

        return -1;
    }
};
