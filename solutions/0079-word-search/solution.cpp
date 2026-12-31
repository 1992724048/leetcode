#include <algorithm>
#include <array>
#include <cstddef>
#include <cstdint>
#include <span>
#include <string>
#include <string_view>
#include <vector>

namespace {

constexpr int kBoardStride = 8;
constexpr int kMaxBoardSide = 6;
constexpr int kPaddedCellCount = kBoardStride * kBoardStride;
constexpr int kCharacterCount = 256;
constexpr char kBorderCell = '#';

using CellBuffer = std::array<char, kPaddedCellCount>;
using CharacterCounts = std::array<int, kCharacterCount>;

struct SearchFrame {
    std::size_t word_index;
    int cell;
    std::uint64_t visited;
};

auto search_from(std::span<const char> cells, std::string_view word, SearchFrame frame) -> bool {
    const std::size_t next_index = frame.word_index + 1;
    if (next_index == word.size()) {
        return true;
    }

    const char next_char = word[next_index];
    constexpr std::array<int, 4> neighbor_offsets{-kBoardStride, kBoardStride, -1, 1};
    return std::ranges::any_of(neighbor_offsets, [&](const int offset) -> bool {
        const int neighbor = frame.cell + offset;
        const auto neighbor_bit = std::uint64_t{1} << static_cast<unsigned>(neighbor);
        if ((frame.visited & neighbor_bit) != 0) {
            return false;
        }

        if (cells[static_cast<std::size_t>(neighbor)] != next_char) {
            return false;
        }

        return search_from(cells, word, SearchFrame{.word_index = next_index, .cell = neighbor, .visited = frame.visited | neighbor_bit});
    });
}

}  // namespace

class Solution {
public:
    auto exist(std::vector<std::vector<char>>& board, std::string word) -> bool {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        if (board.empty() || board.front().empty()) {
            return false;
        }

        if (word.empty()) {
            return true;
        }

        const int row_count = static_cast<int>(board.size());
        const int column_count = static_cast<int>(board.front().size());
        if (row_count > kMaxBoardSide || column_count > kMaxBoardSide) {
            // The padded grid only fits boards within the 6 x 6 problem constraint.
            return false;
        }

        CellBuffer cells;
        cells.fill(kBorderCell);
        const std::span<char> cell_view{cells};
        CharacterCounts board_counts{};
        const std::span<int> board_count_view{board_counts};
        for (int row = 0; row < row_count; ++row) {
            for (int column = 0; column < column_count; ++column) {
                const char letter = board[static_cast<std::size_t>(row)][static_cast<std::size_t>(column)];
                const int cell = ((row + 1) * kBoardStride) + (column + 1);
                cell_view[static_cast<std::size_t>(cell)] = letter;
                ++board_count_view[static_cast<std::size_t>(static_cast<unsigned char>(letter))];
            }
        }

        CharacterCounts word_counts{};
        const std::span<int> word_count_view{word_counts};
        for (const char letter : word) {
            ++word_count_view[static_cast<std::size_t>(static_cast<unsigned char>(letter))];
        }

        for (std::size_t character = 0; character < word_counts.size(); ++character) {
            if (word_count_view[character] > board_count_view[character]) {
                return false;
            }
        }

        const auto first_char_count = board_count_view[static_cast<std::size_t>(static_cast<unsigned char>(word.front()))];
        const auto last_char_count = board_count_view[static_cast<std::size_t>(static_cast<unsigned char>(word.back()))];
        if (last_char_count < first_char_count) {
            std::ranges::reverse(word);
        }

        const std::string_view word_view = word;
        const char start_char = word_view.front();
        for (int row = 1; row <= row_count; ++row) {
            for (int column = 1; column <= column_count; ++column) {
                const int cell = (row * kBoardStride) + column;
                if (cell_view[static_cast<std::size_t>(cell)] != start_char) {
                    continue;
                }

                const SearchFrame frame{.word_index = 0, .cell = cell, .visited = std::uint64_t{1} << static_cast<unsigned>(cell)};
                if (search_from(cell_view, word_view, frame)) {
                    return true;
                }
            }
        }

        return false;
    }
};
