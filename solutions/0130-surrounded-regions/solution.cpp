#include <array>
#include <cstddef>
#include <queue>
#include <utility>
#include <vector>

namespace {

constexpr char open_cell = 'O';
constexpr char blocked_cell = 'X';
constexpr char safe_mark = '#';
constexpr std::array<std::pair<int, int>, 4> directions = {{
    {-1, 0},
    {1, 0},
    {0, 1},
    {0, -1},
}};

auto mark_border_connected(std::vector<std::vector<char>>& board) -> void {
    const int row_count = static_cast<int>(board.size());
    const int column_count = static_cast<int>(board.front().size());
    std::queue<std::pair<int, int>> pending;

    const auto enqueue_if_open = [&board, &pending](int row, int column) -> void {
        const auto row_index = static_cast<std::size_t>(row);
        const auto column_index = static_cast<std::size_t>(column);
        if (board.at(row_index).at(column_index) == open_cell) {
            board.at(row_index).at(column_index) = safe_mark;
            pending.emplace(row, column);
        }
    };

    for (int column = 0; column < column_count; ++column) {
        enqueue_if_open(0, column);
        enqueue_if_open(row_count - 1, column);
    }

    for (int row = 0; row < row_count; ++row) {
        enqueue_if_open(row, 0);
        enqueue_if_open(row, column_count - 1);
    }

    while (!pending.empty()) {
        const auto [row, column] = pending.front();
        pending.pop();
        for (const auto& [row_delta, column_delta] : directions) {
            const int next_row = row + row_delta;
            const int next_column = column + column_delta;
            const bool inside_rows = next_row >= 0 && next_row < row_count;
            const bool inside_columns = next_column >= 0 && next_column < column_count;
            if (inside_rows && inside_columns) {
                enqueue_if_open(next_row, next_column);
            }
        }
    }
}

}  // namespace

class Solution {
public:
    auto solve(std::vector<std::vector<char>>& board) -> void {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        if (board.empty() || board.front().empty()) {
            return;
        }

        mark_border_connected(board);

        for (auto& row : board) {
            for (char& cell : row) {
                if (cell == open_cell) {
                    cell = blocked_cell;
                } else if (cell == safe_mark) {
                    cell = open_cell;
                }
            }
        }
    }
};
