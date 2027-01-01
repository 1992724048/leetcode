#include <algorithm>
#include <cstddef>
#include <cstdlib>
#include <vector>

namespace {

auto manhattan_distance(const std::vector<int>& cell, int center_row, int center_col) -> int {  // NOLINT(bugprone-easily-swappable-parameters): 行、列坐标语义不同，由调用顺序约定
    return std::abs(cell[0] - center_row) + std::abs(cell[1] - center_col);
}

}  // namespace

class Solution {
public:
    auto allCellsDistOrder(int rows, int cols, int center_row, int center_col) -> std::vector<std::vector<int>> {  // NOLINT(readability-convert-member-functions-to-static,bugprone-easily-swappable-parameters): LeetCode template requires a non-static member function with its fixed parameter order
        std::vector<std::vector<int>> cells;
        cells.reserve(static_cast<std::size_t>(rows) * static_cast<std::size_t>(cols));
        for (int row = 0; row < rows; ++row) {
            for (int col = 0; col < cols; ++col) {
                cells.push_back({row, col});
            }
        }

        std::ranges::sort(cells, [center_row, center_col](const std::vector<int>& lhs, const std::vector<int>& rhs) -> bool {
            return manhattan_distance(lhs, center_row, center_col) < manhattan_distance(rhs, center_row, center_col);
        });

        return cells;
    }
};
