#include <array>
#include <cstddef>
#include <queue>
#include <utility>
#include <vector>

class Solution {
public:
    auto numEnclaves(std::vector<std::vector<int>>& grid) -> int {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        const int row_count = static_cast<int>(grid.size());
        const int col_count = static_cast<int>(grid.front().size());
        std::queue<std::pair<int, int>> pending;

        const auto push_boundary_land = [&grid, &pending, row_count, col_count](int row, int col) -> void {
            if (row < 0 || row >= row_count || col < 0 || col >= col_count) {
                return;
            }

            const auto row_index = static_cast<std::size_t>(row);
            const auto col_index = static_cast<std::size_t>(col);
            if (grid[row_index][col_index] != 1) {
                return;
            }

            grid[row_index][col_index] = 0;
            pending.emplace(row, col);
        };

        for (int row = 0; row < row_count; ++row) {
            push_boundary_land(row, 0);
            push_boundary_land(row, col_count - 1);
        }

        for (int col = 0; col < col_count; ++col) {
            push_boundary_land(0, col);
            push_boundary_land(row_count - 1, col);
        }

        constexpr std::array directions{std::pair{-1, 0}, std::pair{1, 0}, std::pair{0, -1}, std::pair{0, 1}};
        while (!pending.empty()) {
            const auto [row, col] = pending.front();
            pending.pop();
            for (const auto& [row_delta, col_delta] : directions) {
                push_boundary_land(row + row_delta, col + col_delta);
            }
        }

        int enclaves = 0;
        for (const auto& line : grid) {
            for (const int cell : line) {
                enclaves += cell;
            }
        }

        return enclaves;
    }
};
