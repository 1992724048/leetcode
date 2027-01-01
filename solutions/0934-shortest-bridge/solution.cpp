#include <array>
#include <cstddef>
#include <queue>
#include <utility>
#include <vector>

class Solution {
public:
    auto shortestBridge(std::vector<std::vector<int>>& grid) -> int {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        const int size = static_cast<int>(grid.size());
        std::vector<std::vector<int>> steps(static_cast<std::size_t>(size), std::vector<int>(static_cast<std::size_t>(size), -1));
        std::queue<Cell> frontier;
        collect_island(grid, steps, frontier, find_first_land(grid));

        return spread(grid, steps, frontier);
    }

private:
    using Cell = std::pair<int, int>;
    static constexpr std::array<Cell, 4> kDirections{{{1, 0}, {-1, 0}, {0, 1}, {0, -1}}};

    static auto find_first_land(const std::vector<std::vector<int>>& grid) -> Cell {
        const int size = static_cast<int>(grid.size());
        for (int row = 0; row < size; ++row) {
            for (int col = 0; col < size; ++col) {
                if (grid[static_cast<std::size_t>(row)][static_cast<std::size_t>(col)] == 1) {
                    return {row, col};
                }
            }
        }

        return {0, 0};
    }

    static auto is_inside(const int row, const int col, const int size) -> bool {
        return row >= 0 && row < size && col >= 0 && col < size;
    }

    static auto step_at(std::vector<std::vector<int>>& steps, const int row, const int col) -> int& {
        return steps[static_cast<std::size_t>(row)][static_cast<std::size_t>(col)];
    }

    static auto collect_island(const std::vector<std::vector<int>>& grid, std::vector<std::vector<int>>& steps, std::queue<Cell>& frontier, const Cell start) -> void {
        const int size = static_cast<int>(grid.size());
        step_at(steps, start.first, start.second) = 0;
        std::vector<Cell> stack{start};

        while (!stack.empty()) {
            const auto [row, col] = stack.back();
            stack.pop_back();
            frontier.emplace(row, col);

            for (const auto& [row_offset, col_offset] : kDirections) {
                const int next_row = row + row_offset;
                const int next_col = col + col_offset;
                const bool is_land = is_inside(next_row, next_col, size) && grid[static_cast<std::size_t>(next_row)][static_cast<std::size_t>(next_col)] == 1;
                if (!is_land || step_at(steps, next_row, next_col) != -1) {
                    continue;
                }

                step_at(steps, next_row, next_col) = 0;
                stack.emplace_back(next_row, next_col);
            }
        }
    }

    static auto spread(const std::vector<std::vector<int>>& grid, std::vector<std::vector<int>>& steps, std::queue<Cell>& frontier) -> int {
        const int size = static_cast<int>(grid.size());

        while (!frontier.empty()) {
            const auto [row, col] = frontier.front();
            frontier.pop();
            const int current_step = step_at(steps, row, col);

            for (const auto& [row_offset, col_offset] : kDirections) {
                const int next_row = row + row_offset;
                const int next_col = col + col_offset;
                if (!is_inside(next_row, next_col, size) || step_at(steps, next_row, next_col) != -1) {
                    continue;
                }

                if (grid[static_cast<std::size_t>(next_row)][static_cast<std::size_t>(next_col)] == 1) {
                    return current_step;
                }

                step_at(steps, next_row, next_col) = current_step + 1;
                frontier.emplace(next_row, next_col);
            }
        }

        return -1;
    }
};
