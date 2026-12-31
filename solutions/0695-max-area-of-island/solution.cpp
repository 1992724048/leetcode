#include <algorithm>
#include <array>
#include <cstddef>
#include <utility>
#include <vector>

namespace {

struct IslandDirection {
    int row_offset;
    int column_offset;
};

constexpr std::array<IslandDirection, 4> island_directions{
    IslandDirection{.row_offset = -1, .column_offset = 0},
    IslandDirection{.row_offset = 1, .column_offset = 0},
    IslandDirection{.row_offset = 0, .column_offset = -1},
    IslandDirection{.row_offset = 0, .column_offset = 1},
};

}  // namespace

class Solution {
public:
    auto maxAreaOfIsland(std::vector<std::vector<int>>& grid) -> int {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        const std::size_t row_count = grid.size();
        if (row_count == 0) {
            return 0;
        }

        const std::size_t column_count = grid.front().size();
        const int row_limit = static_cast<int>(row_count);
        const int column_limit = static_cast<int>(column_count);
        int max_area = 0;
        for (std::size_t start_row = 0; start_row < row_count; ++start_row) {
            for (std::size_t start_column = 0; start_column < column_count; ++start_column) {
                if (grid[start_row][start_column] == 0) {
                    continue;
                }

                int area = 0;
                std::vector<std::pair<std::size_t, std::size_t>> stack;
                stack.emplace_back(start_row, start_column);
                grid[start_row][start_column] = 0;
                while (!stack.empty()) {
                    const auto [current_row, current_column] = stack.back();
                    stack.pop_back();
                    ++area;

                    for (const IslandDirection& direction : island_directions) {
                        const int next_row = static_cast<int>(current_row) + direction.row_offset;
                        const int next_column = static_cast<int>(current_column) + direction.column_offset;
                        if (next_row < 0 || next_row >= row_limit || next_column < 0 || next_column >= column_limit) {
                            continue;
                        }

                        const auto row_index = static_cast<std::size_t>(next_row);
                        const auto column_index = static_cast<std::size_t>(next_column);
                        if (grid[row_index][column_index] == 0) {
                            continue;
                        }

                        grid[row_index][column_index] = 0;
                        stack.emplace_back(row_index, column_index);
                    }
                }

                max_area = std::max(max_area, area);
            }
        }

        return max_area;
    }
};
