#include <algorithm>
#include <array>
#include <cstddef>
#include <string>
#include <vector>

namespace {

constexpr std::size_t board_side = 3;
constexpr std::size_t cell_count = board_side * board_side;
constexpr std::size_t line_count = 8;

struct LineCells {
    std::size_t first;
    std::size_t second;
    std::size_t third;
};

constexpr std::array<LineCells, line_count> winning_lines{
    LineCells{.first = 0, .second = 1, .third = 2},
    LineCells{.first = 3, .second = 4, .third = 5},
    LineCells{.first = 6, .second = 7, .third = 8},
    LineCells{.first = 0, .second = 3, .third = 6},
    LineCells{.first = 1, .second = 4, .third = 7},
    LineCells{.first = 2, .second = 5, .third = 8},
    LineCells{.first = 0, .second = 4, .third = 8},
    LineCells{.first = 2, .second = 4, .third = 6},
};

auto is_winning(const std::array<char, cell_count>& cells, const char mark) -> bool {
    return std::ranges::any_of(winning_lines, [&cells, mark](const LineCells& line) -> bool {
        return cells.at(line.first) == mark && cells.at(line.second) == mark && cells.at(line.third) == mark;
    });
}

}  // namespace

class Solution {
public:
    auto validTicTacToe(std::vector<std::string>& board) -> bool {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        std::array<char, cell_count> cells{};
        int x_count = 0;
        int o_count = 0;
        for (std::size_t row = 0; row < board_side; ++row) {
            for (std::size_t column = 0; column < board_side; ++column) {
                const char cell = board[row][column];
                cells.at((row * board_side) + column) = cell;
                if (cell == 'X') {
                    ++x_count;
                } else if (cell == 'O') {
                    ++o_count;
                }
            }
        }

        if (x_count != o_count && x_count != o_count + 1) {
            return false;
        }

        const bool x_wins = is_winning(cells, 'X');
        const bool o_wins = is_winning(cells, 'O');
        if (x_wins && o_wins) {
            return false;
        }
        if (x_wins) {
            return x_count == o_count + 1;
        }
        if (o_wins) {
            return x_count == o_count;
        }

        return true;
    }
};
