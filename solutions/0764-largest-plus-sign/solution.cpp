#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <vector>

class Solution {
public:
    auto orderOfLargestPlusSign(int n, std::vector<std::vector<int>>& mines) -> int {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        const auto side = static_cast<std::size_t>(n);
        const std::size_t cell_count = side * side;
        std::vector<std::uint8_t> open(cell_count, 1);
        for (const std::vector<int>& mine : mines) {
            const auto row = static_cast<std::size_t>(mine[0]);
            const auto col = static_cast<std::size_t>(mine[1]);
            open[row * side + col] = 0;
        }

        std::vector<std::uint16_t> left(cell_count, 0);
        std::vector<std::uint16_t> right(cell_count, 0);
        std::vector<std::uint16_t> up(cell_count, 0);
        std::vector<std::uint16_t> down(cell_count, 0);

        for (std::size_t row = 0; row < side; ++row) {
            const std::size_t row_base = row * side;
            for (std::size_t col = 0; col < side; ++col) {
                const std::size_t index = row_base + col;
                if (open[index] == 0) {
                    continue;
                }
                left[index] = static_cast<std::uint16_t>((col > 0 ? left[index - 1] : 0) + 1);
            }
            for (std::size_t column = side; column > 0; --column) {
                const std::size_t index = row_base + column - 1;
                if (open[index] == 0) {
                    continue;
                }
                right[index] = static_cast<std::uint16_t>((column < side ? right[index + 1] : 0) + 1);
            }
        }

        for (std::size_t col = 0; col < side; ++col) {
            for (std::size_t row = 0; row < side; ++row) {
                const std::size_t index = row * side + col;
                if (open[index] == 0) {
                    continue;
                }
                up[index] = static_cast<std::uint16_t>((row > 0 ? up[index - side] : 0) + 1);
            }
            for (std::size_t row = side; row > 0; --row) {
                const std::size_t index = (row - 1) * side + col;
                if (open[index] == 0) {
                    continue;
                }
                down[index] = static_cast<std::uint16_t>((row < side ? down[index + side] : 0) + 1);
            }
        }

        int best = 0;
        for (std::size_t index = 0; index < cell_count; ++index) {
            if (open[index] == 0) {
                continue;
            }
            const int arm = std::min(std::min(left[index], right[index]), std::min(up[index], down[index]));
            best = std::max(best, arm);
        }
        return best;
    }
};
