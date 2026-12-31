#include <array>
#include <cstddef>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

namespace {

auto search_from(std::vector<std::vector<char>>& board, std::string_view word, std::size_t word_index, int row, int column) -> bool {
    if (word_index == word.size()) {
        return true;
    }

    const int row_count = static_cast<int>(board.size());
    const int column_count = static_cast<int>(board.front().size());
    if (row < 0 || row >= row_count || column < 0 || column >= column_count) {
        return false;
    }

    const auto board_row = static_cast<std::size_t>(row);
    const auto board_column = static_cast<std::size_t>(column);
    if (board[board_row][board_column] != word[word_index]) {
        return false;
    }

    constexpr std::array<std::pair<int, int>, 4> neighbor_offsets{{{1, 0}, {-1, 0}, {0, 1}, {0, -1}}};

    const char stored = board[board_row][board_column];
    board[board_row][board_column] = '#';

    bool found = false;
    for (const auto& [row_delta, column_delta] : neighbor_offsets) {
        if (search_from(board, word, word_index + 1, row + row_delta, column + column_delta)) {
            found = true;
            break;
        }
    }

    board[board_row][board_column] = stored;
    return found;
}

}  // namespace

class Solution {
public:
    auto exist(std::vector<std::vector<char>>& board, std::string word) -> bool {  // NOLINT(readability-convert-member-functions-to-static, performance-unnecessary-value-param): LeetCode template requires a non-static member function with a by-value string parameter
        const int row_count = static_cast<int>(board.size());
        const int column_count = static_cast<int>(board.front().size());

        for (int row = 0; row < row_count; ++row) {
            for (int column = 0; column < column_count; ++column) {
                if (search_from(board, word, 0, row, column)) {
                    return true;
                }
            }
        }

        return false;
    }
};
