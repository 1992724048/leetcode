#include <array>
#include <bitset>
#include <cstddef>
#include <vector>

class Solution {
public:
    auto isValidSudoku(std::vector<std::vector<char>>& board) -> bool {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        constexpr std::size_t board_size = 9;
        constexpr std::size_t box_side = 3;
        constexpr std::size_t boxes_per_line = 3;

        std::array<std::bitset<board_size>, board_size> row_digits{};
        std::array<std::bitset<board_size>, board_size> column_digits{};
        std::array<std::bitset<board_size>, board_size> box_digits{};

        for (std::size_t row = 0; row < board_size; ++row) {
            for (std::size_t column = 0; column < board_size; ++column) {
                const char cell = board.at(row).at(column);
                if (cell == '.') {
                    continue;
                }

                const auto digit = static_cast<std::size_t>(cell - '1');
                const std::size_t box = ((row / box_side) * boxes_per_line) + (column / box_side);
                const bool already_seen = row_digits.at(row).test(digit) || column_digits.at(column).test(digit) || box_digits.at(box).test(digit);
                if (already_seen) {
                    return false;
                }

                row_digits.at(row).set(digit);
                column_digits.at(column).set(digit);
                box_digits.at(box).set(digit);
            }
        }

        return true;
    }
};
