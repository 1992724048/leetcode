#include <array>
#include <cstddef>
#include <queue>
#include <utility>
#include <vector>

namespace {

constexpr std::array<std::pair<int, int>, 4> neighbor_offsets = {
    std::pair{-1, 0},
    std::pair{1, 0},
    std::pair{0, -1},
    std::pair{0, 1}};

auto flood_island(std::vector<std::vector<char>>& grid, const std::pair<int, int> start) -> void {
    const int row_count = static_cast<int>(grid.size());
    const int col_count = static_cast<int>(grid.front().size());
    std::queue<std::pair<int, int>> pending;
    pending.push(start);
    grid[static_cast<std::size_t>(start.first)][static_cast<std::size_t>(start.second)] = '0';

    while (!pending.empty()) {
        const auto [row, col] = pending.front();
        pending.pop();

        for (const auto& [row_offset, col_offset] : neighbor_offsets) {
            const int next_row = row + row_offset;
            const int next_col = col + col_offset;
            if (next_row < 0 || next_row >= row_count || next_col < 0 || next_col >= col_count) {
                continue;
            }

            char& cell = grid[static_cast<std::size_t>(next_row)][static_cast<std::size_t>(next_col)];
            if (cell != '1') {
                continue;
            }

            cell = '0';
            pending.emplace(next_row, next_col);
        }
    }
}

}  // namespace

class Solution {
public:
    auto numIslands(std::vector<std::vector<char>>& grid) -> int {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        const int row_count = static_cast<int>(grid.size());
        const int col_count = static_cast<int>(grid.front().size());
        int island_count = 0;

        for (int row = 0; row < row_count; ++row) {
            for (int col = 0; col < col_count; ++col) {
                if (grid[static_cast<std::size_t>(row)][static_cast<std::size_t>(col)] != '1') {
                    continue;
                }

                ++island_count;
                flood_island(grid, std::pair{row, col});
            }
        }

        return island_count;
    }
};
