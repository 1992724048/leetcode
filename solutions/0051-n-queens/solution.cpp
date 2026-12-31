#include <bit>
#include <cstddef>
#include <cstdint>
#include <string>
#include <vector>

namespace {

constexpr char queen_mark = 'Q';
constexpr char empty_mark = '.';

struct QueenSearch {
    std::size_t board_size;
    std::uint32_t all_columns;
    std::vector<std::string> board;
    std::vector<std::vector<std::string>> solutions;

    auto search(std::size_t row, std::uint32_t columns, std::uint32_t descending, std::uint32_t ascending) -> void {
        if (row == board_size) {
            solutions.push_back(board);
            return;
        }

        std::uint32_t available = all_columns & ~(columns | descending | ascending);
        while (available != 0) {
            const std::uint32_t column_bit = available & (~available + std::uint32_t{1});
            available ^= column_bit;

            const auto column = static_cast<std::size_t>(std::countr_zero(column_bit));
            board.at(row).at(column) = queen_mark;
            search(row + 1, columns | column_bit, (descending | column_bit) << 1, (ascending | column_bit) >> 1);
            board.at(row).at(column) = empty_mark;
        }
    }
};

}  // namespace

class Solution {
public:
    auto solveNQueens(int n) -> std::vector<std::vector<std::string>> {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        const auto board_size = static_cast<std::size_t>(n);
        const std::uint32_t all_columns = (std::uint32_t{1} << board_size) - 1;

        QueenSearch search{
            .board_size = board_size,
            .all_columns = all_columns,
            .board = std::vector<std::string>(board_size, std::string(board_size, empty_mark)),
            .solutions = {},
        };
        search.search(0, 0, 0, 0);

        return search.solutions;
    }
};
