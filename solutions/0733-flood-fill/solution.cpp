#include <array>
#include <cstddef>
#include <queue>
#include <utility>
#include <vector>

namespace {

struct FillDirection {
    int row_offset;
    int column_offset;
};

constexpr std::array<FillDirection, 4> fill_directions{
    FillDirection{.row_offset = -1, .column_offset = 0},
    FillDirection{.row_offset = 1, .column_offset = 0},
    FillDirection{.row_offset = 0, .column_offset = -1},
    FillDirection{.row_offset = 0, .column_offset = 1},
};

}  // namespace

class Solution {
public:
    auto floodFill(std::vector<std::vector<int>>& image, int sr, int sc, int color) -> std::vector<std::vector<int>> {  // NOLINT(readability-convert-member-functions-to-static,readability-identifier-length,bugprone-easily-swappable-parameters): LeetCode template fixes the non-static member signature and parameter names
        const auto start_row = static_cast<std::size_t>(sr);
        const auto start_column = static_cast<std::size_t>(sc);
        const int original_color = image[start_row][start_column];
        if (original_color == color) {
            return image;
        }

        const int row_count = static_cast<int>(image.size());
        const int column_count = static_cast<int>(image.front().size());
        std::queue<std::pair<int, int>> pending;
        pending.emplace(sr, sc);
        image[start_row][start_column] = color;

        while (!pending.empty()) {
            const auto [row, column] = pending.front();
            pending.pop();
            for (const FillDirection& direction : fill_directions) {
                const int next_row = row + direction.row_offset;
                const int next_column = column + direction.column_offset;
                if (next_row < 0 || next_row >= row_count || next_column < 0 || next_column >= column_count) {
                    continue;
                }

                const auto row_index = static_cast<std::size_t>(next_row);
                const auto column_index = static_cast<std::size_t>(next_column);
                if (image[row_index][column_index] != original_color) {
                    continue;
                }

                image[row_index][column_index] = color;
                pending.emplace(next_row, next_column);
            }
        }

        return image;
    }
};
