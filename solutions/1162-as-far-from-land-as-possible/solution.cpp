#include <array>
#include <cstddef>
#include <queue>
#include <utility>
#include <vector>

class Solution {
public:
    auto maxDistance(std::vector<std::vector<int>>& grid) -> int {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        const int row_count = static_cast<int>(grid.size());
        const int column_count = static_cast<int>(grid[0].size());
        std::queue<std::pair<int, int>> frontier;
        int land_count = 0;

        for (int row = 0; row < row_count; ++row) {
            for (int column = 0; column < column_count; ++column) {
                if (grid[static_cast<std::size_t>(row)][static_cast<std::size_t>(column)] == 1) {
                    frontier.emplace(row, column);
                    ++land_count;
                }
            }
        }
        if (land_count == 0 || land_count == row_count * column_count) {
            return -1;
        }

        constexpr std::array<int, 4> kRowDelta{-1, 1, 0, 0};
        constexpr std::array<int, 4> kColumnDelta{0, 0, -1, 1};
        int distance = -1;
        while (!frontier.empty()) {
            const std::size_t layer_size = frontier.size();
            for (std::size_t visited = 0; visited < layer_size; ++visited) {
                const std::pair<int, int> cell = frontier.front();
                frontier.pop();
                const int row = cell.first;
                const int column = cell.second;

                for (std::size_t direction = 0; direction < kRowDelta.size(); ++direction) {
                    const int next_row = row + kRowDelta.at(direction);
                    const int next_column = column + kColumnDelta.at(direction);
                    if (next_row < 0 || next_row >= row_count || next_column < 0 || next_column >= column_count) {
                        continue;
                    }
                    if (grid[static_cast<std::size_t>(next_row)][static_cast<std::size_t>(next_column)] != 0) {
                        continue;
                    }

                    grid[static_cast<std::size_t>(next_row)][static_cast<std::size_t>(next_column)] = 1;
                    frontier.emplace(next_row, next_column);
                }
            }
            ++distance;
        }

        return distance;
    }
};
