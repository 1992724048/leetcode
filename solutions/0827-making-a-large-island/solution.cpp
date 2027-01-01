#include <algorithm>
#include <array>
#include <cstddef>
#include <utility>
#include <vector>

class Solution {
public:
    auto largestIsland(std::vector<std::vector<int>>& grid) -> int {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        const std::size_t side_size = grid.size();
        std::vector<std::vector<int>> labels(side_size, std::vector<int>(side_size, 0));
        const std::vector<int> areas = label_components(grid, labels);

        int best = 0;
        for (const int area : areas) {
            best = std::max(best, area);
        }

        const int side = static_cast<int>(side_size);
        for (int row = 0; row < side; ++row) {
            for (int column = 0; column < side; ++column) {
                const auto row_index = static_cast<std::size_t>(row);
                const auto column_index = static_cast<std::size_t>(column);
                if (grid[row_index][column_index] == 0) {
                    const int merged = merged_area(labels, areas, std::pair<int, int>{row, column});
                    best = std::max(best, merged);
                }
            }
        }

        return best;
    }

private:
    static auto label_components(const std::vector<std::vector<int>>& grid,
                                 std::vector<std::vector<int>>& labels) -> std::vector<int> {
        const std::size_t side = grid.size();
        std::vector<int> areas;
        for (std::size_t row = 0; row < side; ++row) {
            for (std::size_t column = 0; column < side; ++column) {
                if (grid[row][column] != 1 || labels[row][column] != 0) {
                    continue;
                }
                const int label = static_cast<int>(areas.size()) + 1;
                const std::pair<int, int> start{static_cast<int>(row), static_cast<int>(column)};
                areas.push_back(flood_fill(grid, labels, start, label));
            }
        }
        return areas;
    }

    static auto flood_fill(const std::vector<std::vector<int>>& grid,
                           std::vector<std::vector<int>>& labels,
                           const std::pair<int, int>& start,
                           int label) -> int {
        constexpr std::array<std::array<int, 2>, 4> directions{{{0, 1}, {0, -1}, {1, 0}, {-1, 0}}};
        const int side = static_cast<int>(grid.size());
        std::vector<std::pair<int, int>> stack;
        stack.push_back(start);
        labels[static_cast<std::size_t>(start.first)][static_cast<std::size_t>(start.second)] = label;

        int area = 0;
        while (!stack.empty()) {
            const auto [current_row, current_column] = stack.back();
            stack.pop_back();
            ++area;

            for (const auto& direction : directions) {
                const int next_row = current_row + direction[0];
                const int next_column = current_column + direction[1];
                if (next_row < 0 || next_row >= side || next_column < 0 || next_column >= side) {
                    continue;
                }
                const auto next_row_index = static_cast<std::size_t>(next_row);
                const auto next_column_index = static_cast<std::size_t>(next_column);
                if (grid[next_row_index][next_column_index] != 1 || labels[next_row_index][next_column_index] != 0) {
                    continue;
                }
                labels[next_row_index][next_column_index] = label;
                stack.emplace_back(next_row, next_column);
            }
        }
        return area;
    }

    static auto merged_area(const std::vector<std::vector<int>>& labels,
                            const std::vector<int>& areas,
                            const std::pair<int, int>& cell) -> int {
        constexpr std::array<std::array<int, 2>, 4> directions{{{0, 1}, {0, -1}, {1, 0}, {-1, 0}}};
        const int side = static_cast<int>(labels.size());
        std::array<int, 4> neighbor_labels{};
        int neighbor_count = 0;

        for (const auto& direction : directions) {
            const int next_row = cell.first + direction[0];
            const int next_column = cell.second + direction[1];
            if (next_row < 0 || next_row >= side || next_column < 0 || next_column >= side) {
                continue;
            }
            const int label = labels[static_cast<std::size_t>(next_row)][static_cast<std::size_t>(next_column)];
            if (label == 0) {
                continue;
            }

            bool duplicate = false;
            for (int pos = 0; pos < neighbor_count; ++pos) {
                if (neighbor_labels.at(static_cast<std::size_t>(pos)) == label) {
                    duplicate = true;
                    break;
                }
            }
            if (!duplicate) {
                neighbor_labels.at(static_cast<std::size_t>(neighbor_count)) = label;
                ++neighbor_count;
            }
        }

        int merged = 1;
        for (int pos = 0; pos < neighbor_count; ++pos) {
            const int label = neighbor_labels.at(static_cast<std::size_t>(pos));
            merged += areas[static_cast<std::size_t>(label - 1)];
        }
        return merged;
    }
};
