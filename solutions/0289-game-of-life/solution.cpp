#include <cstddef>
#include <vector>

namespace {

auto count_live_neighbors(const std::vector<std::vector<int>>& board, const std::size_t row, const std::size_t col) -> int {  // NOLINT(bugprone-easily-swappable-parameters): row and col are coordinates in distinct dimensions
    const int row_count = static_cast<int>(board.size());
    const int col_count = static_cast<int>(board.front().size());
    int live_count = 0;

    for (int row_offset = -1; row_offset <= 1; ++row_offset) {
        for (int col_offset = -1; col_offset <= 1; ++col_offset) {
            if (row_offset == 0 && col_offset == 0) {
                continue;
            }

            const int neighbor_row = static_cast<int>(row) + row_offset;
            const int neighbor_col = static_cast<int>(col) + col_offset;
            if (neighbor_row < 0 || neighbor_row >= row_count || neighbor_col < 0 || neighbor_col >= col_count) {
                continue;
            }

            live_count += board[static_cast<std::size_t>(neighbor_row)][static_cast<std::size_t>(neighbor_col)] & 1;
        }
    }

    return live_count;
}

auto survives_next_generation(const bool alive, const int live_neighbors) -> bool {
    if (alive) {
        return live_neighbors == 2 || live_neighbors == 3;
    }

    return live_neighbors == 3;
}

}  // namespace

class Solution {
public:
    auto gameOfLife(std::vector<std::vector<int>>& board) -> void {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        const std::size_t row_count = board.size();
        const std::size_t col_count = board.front().size();

        for (std::size_t row = 0; row < row_count; ++row) {
            for (std::size_t col = 0; col < col_count; ++col) {
                const bool alive = (board[row][col] & 1) != 0;
                const bool next_alive = survives_next_generation(alive, count_live_neighbors(board, row, col));
                board[row][col] |= static_cast<int>(next_alive) << 1;
            }
        }

        for (std::size_t row = 0; row < row_count; ++row) {
            for (std::size_t col = 0; col < col_count; ++col) {
                board[row][col] >>= 1;
            }
        }
    }
};
