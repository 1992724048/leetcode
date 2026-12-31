#include <array>
#include <cstddef>
#include <queue>
#include <utility>
#include <vector>

namespace {

using Coordinate = std::pair<int, int>;
using ReachGrid = std::vector<std::vector<bool>>;

auto mark_reachable(const std::vector<std::vector<int>>& heights, const std::vector<Coordinate>& sources) -> ReachGrid {
    const auto row_total = static_cast<int>(heights.size());
    const auto col_total = static_cast<int>(heights[0].size());

    ReachGrid reachable(heights.size(), std::vector<bool>(heights[0].size(), false));
    std::queue<Coordinate> pending;
    for (const auto& [row, col] : sources) {
        if (!reachable[row][col]) {
            reachable[row][col] = true;
            pending.emplace(row, col);
        }
    }

    constexpr std::array<Coordinate, 4> directions = {
        Coordinate{-1, 0},
        Coordinate{1, 0},
        Coordinate{0, -1},
        Coordinate{0, 1},
    };

    while (!pending.empty()) {
        const auto [row, col] = pending.front();
        pending.pop();

        for (const auto& [row_offset, col_offset] : directions) {
            const auto next_row = row + row_offset;
            const auto next_col = col + col_offset;
            if (next_row < 0 || next_row >= row_total || next_col < 0 || next_col >= col_total) {
                continue;
            }
            if (reachable[next_row][next_col] || heights[next_row][next_col] < heights[row][col]) {
                continue;
            }

            reachable[next_row][next_col] = true;
            pending.emplace(next_row, next_col);
        }
    }

    return reachable;
}

}  // namespace

class Solution {
public:
    auto pacificAtlantic(std::vector<std::vector<int>>& heights) -> std::vector<std::vector<int>> {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template fixes the non-static member signature
        const auto row_total = static_cast<int>(heights.size());
        const auto col_total = static_cast<int>(heights[0].size());

        std::vector<Coordinate> pacific_sources;
        std::vector<Coordinate> atlantic_sources;
        pacific_sources.reserve(heights.size() + heights[0].size());
        atlantic_sources.reserve(heights.size() + heights[0].size());
        for (int col = 0; col < col_total; ++col) {
            pacific_sources.emplace_back(0, col);
            atlantic_sources.emplace_back(row_total - 1, col);
        }
        for (int row = 0; row < row_total; ++row) {
            pacific_sources.emplace_back(row, 0);
            atlantic_sources.emplace_back(row, col_total - 1);
        }

        const auto from_pacific = mark_reachable(heights, pacific_sources);
        const auto from_atlantic = mark_reachable(heights, atlantic_sources);

        std::vector<std::vector<int>> result;
        for (int row = 0; row < row_total; ++row) {
            for (int col = 0; col < col_total; ++col) {
                if (from_pacific[row][col] && from_atlantic[row][col]) {
                    result.push_back({row, col});
                }
            }
        }

        return result;
    }
};
