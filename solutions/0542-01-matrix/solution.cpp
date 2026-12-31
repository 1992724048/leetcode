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
    std::pair{0, 1},
};

}  // namespace

class Solution {
public:
    auto updateMatrix(std::vector<std::vector<int>>& mat) -> std::vector<std::vector<int>> {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        const int rows = static_cast<int>(mat.size());
        const int cols = static_cast<int>(mat.at(0).size());
        std::vector<std::vector<int>> distances(static_cast<std::size_t>(rows), std::vector<int>(static_cast<std::size_t>(cols), -1));
        std::queue<std::pair<int, int>> frontier;

        for (int row = 0; row < rows; ++row) {
            for (int col = 0; col < cols; ++col) {
                if (mat.at(static_cast<std::size_t>(row)).at(static_cast<std::size_t>(col)) == 0) {
                    distances.at(static_cast<std::size_t>(row)).at(static_cast<std::size_t>(col)) = 0;
                    frontier.emplace(row, col);
                }
            }
        }

        while (!frontier.empty()) {
            const auto [row, col] = frontier.front();
            frontier.pop();

            const auto current_row = static_cast<std::size_t>(row);
            const auto current_col = static_cast<std::size_t>(col);
            const int next_distance = distances.at(current_row).at(current_col) + 1;

            for (const auto& [row_offset, col_offset] : neighbor_offsets) {
                const int next_row = row + row_offset;
                const int next_col = col + col_offset;
                const bool inside = next_row >= 0 && next_row < rows && next_col >= 0 && next_col < cols;
                if (!inside) {
                    continue;
                }

                const auto next_row_index = static_cast<std::size_t>(next_row);
                const auto next_col_index = static_cast<std::size_t>(next_col);
                if (distances.at(next_row_index).at(next_col_index) == -1) {
                    distances.at(next_row_index).at(next_col_index) = next_distance;
                    frontier.emplace(next_row, next_col);
                }
            }
        }

        return distances;
    }
};
