#include <array>
#include <cstddef>
#include <cstdint>
#include <vector>

class Solution {
public:
    auto findPaths(int rows, int cols, int max_move, int start_row, int start_column) -> int {  // NOLINT(readability-convert-member-functions-to-static,bugprone-easily-swappable-parameters): LeetCode template requires a non-static member function and positional integer parameters
        constexpr int modulus = 1'000'000'007;
        constexpr std::array<int, 4> row_deltas = {-1, 1, 0, 0};
        constexpr std::array<int, 4> col_deltas = {0, 0, -1, 1};

        const auto row_count = static_cast<std::size_t>(rows);
        const auto col_count = static_cast<std::size_t>(cols);
        std::vector<std::vector<int>> previous(row_count, std::vector<int>(col_count, 0));
        std::vector<std::vector<int>> current(row_count, std::vector<int>(col_count, 0));

        for (int move = 0; move < max_move; ++move) {
            for (std::size_t row = 0; row < row_count; ++row) {
                for (std::size_t col = 0; col < col_count; ++col) {
                    std::int64_t ways = 0;
                    for (std::size_t direction = 0; direction < row_deltas.size(); ++direction) {
                        const int next_row = static_cast<int>(row) + row_deltas.at(direction);
                        const int next_col = static_cast<int>(col) + col_deltas.at(direction);
                        if (next_row < 0 || next_row >= rows || next_col < 0 || next_col >= cols) {
                            ++ways;
                        } else {
                            ways += previous.at(static_cast<std::size_t>(next_row)).at(static_cast<std::size_t>(next_col));
                        }
                    }
                    current.at(row).at(col) = static_cast<int>(ways % modulus);
                }
            }

            previous.swap(current);
        }

        return previous.at(static_cast<std::size_t>(start_row)).at(static_cast<std::size_t>(start_column));
    }
};
