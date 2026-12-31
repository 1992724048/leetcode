#include <array>
#include <bit>
#include <cstddef>
#include <cstdint>
#include <vector>

namespace {

constexpr std::size_t board_size = 9;
constexpr std::size_t box_side = 3;
constexpr std::size_t boxes_per_line = 3;
constexpr std::uint32_t all_digits_mask = (std::uint32_t{1} << board_size) - std::uint32_t{1};

struct DigitMasks {
    std::array<std::uint32_t, board_size> rows{};
    std::array<std::uint32_t, board_size> columns{};
    std::array<std::uint32_t, board_size> boxes{};
};

auto box_index(std::size_t row, std::size_t column) -> std::size_t {
    return ((row / box_side) * boxes_per_line) + (column / box_side);
}

auto collect_digit_masks(const std::vector<std::vector<char>>& board) -> DigitMasks {
    DigitMasks masks;

    for (std::size_t row = 0; row < board_size; ++row) {
        for (std::size_t column = 0; column < board_size; ++column) {
            const char cell = board.at(row).at(column);
            if (cell == '.') {
                continue;
            }

            const std::uint32_t bit = std::uint32_t{1} << static_cast<std::uint32_t>(cell - '1');
            masks.rows.at(row) |= bit;
            masks.columns.at(column) |= bit;
            masks.boxes.at(box_index(row, column)) |= bit;
        }
    }

    return masks;
}

auto fill_board(std::vector<std::vector<char>>& board, DigitMasks& masks) -> bool {
    std::size_t best_row = board_size;
    std::size_t best_column = board_size;
    std::uint32_t best_candidates = 0;
    std::size_t best_candidate_count = board_size + 1;

    for (std::size_t row = 0; row < board_size; ++row) {
        for (std::size_t column = 0; column < board_size; ++column) {
            if (board.at(row).at(column) != '.') {
                continue;
            }

            const std::uint32_t used = masks.rows.at(row) | masks.columns.at(column) | masks.boxes.at(box_index(row, column));
            const std::uint32_t candidates = all_digits_mask & ~used;
            const auto candidate_count = static_cast<std::size_t>(std::popcount(candidates));
            if (candidate_count == 0) {
                return false;
            }

            if (candidate_count < best_candidate_count) {
                best_row = row;
                best_column = column;
                best_candidates = candidates;
                best_candidate_count = candidate_count;
            }
        }
    }

    if (best_row == board_size) {
        return true;
    }

    const std::size_t box = box_index(best_row, best_column);
    for (std::size_t digit = 0; digit < board_size; ++digit) {
        const std::uint32_t bit = std::uint32_t{1} << static_cast<std::uint32_t>(digit);
        if ((best_candidates & bit) == 0) {
            continue;
        }

        board.at(best_row).at(best_column) = static_cast<char>('1' + static_cast<int>(digit));
        masks.rows.at(best_row) |= bit;
        masks.columns.at(best_column) |= bit;
        masks.boxes.at(box) |= bit;

        if (fill_board(board, masks)) {
            return true;
        }

        board.at(best_row).at(best_column) = '.';
        masks.rows.at(best_row) &= ~bit;
        masks.columns.at(best_column) &= ~bit;
        masks.boxes.at(box) &= ~bit;
    }

    return false;
}

}  // namespace

class Solution {
public:
    auto solveSudoku(std::vector<std::vector<char>>& board) -> void {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        DigitMasks masks = collect_digit_masks(board);
        fill_board(board, masks);
    }
};
