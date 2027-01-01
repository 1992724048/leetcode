#include <array>
#include <cstddef>
#include <string>
#include <utility>
#include <vector>

namespace {

auto build_canvas(const std::vector<std::string>& grid) -> std::vector<std::string> {
    const int cell_count = static_cast<int>(grid.size());
    const int scale = cell_count * 3;
    std::vector<std::string> canvas(scale, std::string(scale, ' '));

    for (int row = 0; row < cell_count; ++row) {
        for (int col = 0; col < cell_count; ++col) {
            const char symbol = grid[row][col];
            const int base_row = row * 3;
            const int base_col = col * 3;
            if (symbol == '/') {
                canvas[base_row][base_col + 2] = '#';
                canvas[base_row + 1][base_col + 1] = '#';
                canvas[base_row + 2][base_col] = '#';
            } else if (symbol == '\\') {
                canvas[base_row][base_col] = '#';
                canvas[base_row + 1][base_col + 1] = '#';
                canvas[base_row + 2][base_col + 2] = '#';
            }
        }
    }

    return canvas;
}

auto flood_fill(std::vector<std::string>& canvas, int start_row, int start_col) -> void {  // NOLINT(bugprone-easily-swappable-parameters): start_row and start_col are the two coordinates of one grid position
    const int scale = static_cast<int>(canvas.size());
    const std::array<std::pair<int, int>, 4> neighbor_offsets{
        std::pair{-1, 0}, std::pair{1, 0}, std::pair{0, -1}, std::pair{0, 1},
    };
    std::vector<std::pair<int, int>> pending;
    canvas[start_row][start_col] = '.';
    pending.emplace_back(start_row, start_col);

    while (!pending.empty()) {
        const auto [row, col] = pending.back();
        pending.pop_back();
        for (const auto& [row_delta, col_delta] : neighbor_offsets) {
            const int next_row = row + row_delta;
            const int next_col = col + col_delta;
            if (next_row < 0 || next_row >= scale || next_col < 0 || next_col >= scale) {
                continue;
            }
            if (canvas[next_row][next_col] != ' ') {
                continue;
            }
            canvas[next_row][next_col] = '.';
            pending.emplace_back(next_row, next_col);
        }
    }
}

auto count_regions(std::vector<std::string>& canvas) -> int {
    const int scale = static_cast<int>(canvas.size());
    int regions = 0;

    for (int row = 0; row < scale; ++row) {
        for (int col = 0; col < scale; ++col) {
            if (canvas[row][col] != ' ') {
                continue;
            }
            ++regions;
            flood_fill(canvas, row, col);
        }
    }

    return regions;
}

}  // namespace

class Solution {
public:
    auto regionsBySlashes(std::vector<std::string>& grid) -> int {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        std::vector<std::string> canvas = build_canvas(grid);
        return count_regions(canvas);
    }
};
