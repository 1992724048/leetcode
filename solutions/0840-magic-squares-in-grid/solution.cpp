#include <cstddef>
#include <cstdint>
#include <vector>

namespace {

constexpr int kSide = 3;
constexpr int kMinMagicValue = 1;
constexpr int kMaxMagicValue = 9;

auto is_magic_square(const std::vector<std::vector<int>>& grid, int top_row, int left_col) -> bool {
    std::uint32_t seen = 0U;
    for (int row_offset = 0; row_offset < kSide; ++row_offset) {
        for (int col_offset = 0; col_offset < kSide; ++col_offset) {
            const int value = grid[top_row + row_offset][left_col + col_offset];
            if (value < kMinMagicValue || value > kMaxMagicValue) {
                return false;
            }

            const std::uint32_t bit = std::uint32_t{1} << static_cast<unsigned>(value);
            if ((seen & bit) != 0U) {
                return false;
            }
            seen |= bit;
        }
    }

    int expected_sum = 0;
    for (int col_offset = 0; col_offset < kSide; ++col_offset) {
        expected_sum += grid[top_row][left_col + col_offset];
    }

    for (int offset = 0; offset < kSide; ++offset) {
        int row_sum = 0;
        int col_sum = 0;
        for (int inner = 0; inner < kSide; ++inner) {
            row_sum += grid[top_row + offset][left_col + inner];
            col_sum += grid[top_row + inner][left_col + offset];
        }
        if (row_sum != expected_sum || col_sum != expected_sum) {
            return false;
        }
    }

    const int main_diagonal = grid[top_row][left_col] + grid[top_row + 1][left_col + 1] + grid[top_row + 2][left_col + 2];
    const int anti_diagonal = grid[top_row][left_col + 2] + grid[top_row + 1][left_col + 1] + grid[top_row + 2][left_col];

    return main_diagonal == expected_sum && anti_diagonal == expected_sum;
}

}  // namespace

class Solution {
public:
    auto numMagicSquaresInside(std::vector<std::vector<int>>& grid) -> int {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        const int rows = static_cast<int>(grid.size());
        const int cols = static_cast<int>(grid.front().size());
        if (rows < kSide || cols < kSide) {
            return 0;
        }

        int total = 0;
        for (int top_row = 0; top_row + kSide <= rows; ++top_row) {
            for (int left_col = 0; left_col + kSide <= cols; ++left_col) {
                if (is_magic_square(grid, top_row, left_col)) {
                    ++total;
                }
            }
        }

        return total;
    }
};
