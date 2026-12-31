#include <array>
#include <cstddef>
#include <vector>

namespace {

constexpr std::size_t knight_move_count = 8;
constexpr double knight_move_total = 8.0;
constexpr std::array<int, knight_move_count> row_deltas{2, 2, -2, -2, 1, 1, -1, -1};
constexpr std::array<int, knight_move_count> column_deltas{1, -1, 1, -1, 2, -2, 2, -2};

}  // namespace

class Solution {
public:
    auto knightProbability(int n, int move_limit, int row, int column) -> double {  // NOLINT(readability-convert-member-functions-to-static,bugprone-easily-swappable-parameters): LeetCode template requires a non-static member function with a fixed parameter order
        const auto board_size = static_cast<std::size_t>(n);
        std::vector<double> current(board_size * board_size, 0.0);
        current[(static_cast<std::size_t>(row) * board_size) + static_cast<std::size_t>(column)] = 1.0;

        for (int step = 0; step < move_limit; ++step) {
            std::vector<double> next(board_size * board_size, 0.0);
            for (std::size_t current_row = 0; current_row < board_size; ++current_row) {
                for (std::size_t current_column = 0; current_column < board_size; ++current_column) {
                    const double probability = current[(current_row * board_size) + current_column];
                    if (probability == 0.0) {
                        continue;
                    }

                    for (std::size_t move_index = 0; move_index < knight_move_count; ++move_index) {
                        const int next_row = static_cast<int>(current_row) + row_deltas.at(move_index);
                        const int next_column = static_cast<int>(current_column) + column_deltas.at(move_index);
                        if (next_row < 0 || next_row >= n || next_column < 0 || next_column >= n) {
                            continue;
                        }

                        const auto target_row = static_cast<std::size_t>(next_row);
                        const auto target_column = static_cast<std::size_t>(next_column);
                        next[(target_row * board_size) + target_column] += probability / knight_move_total;
                    }
                }
            }
            current = std::move(next);
        }

        double total_probability = 0.0;
        for (const double probability : current) {
            total_probability += probability;
        }

        return total_probability;
    }
};
