#include <cstddef>
#include <cstdint>

namespace {

struct QueenCounter {
    std::size_t board_size;
    std::uint32_t all_columns;
    int total = 0;

    auto count(std::size_t row, std::uint32_t columns, std::uint32_t descending, std::uint32_t ascending) -> void {
        if (row == board_size) {
            ++total;
            return;
        }

        std::uint32_t available = all_columns & ~(columns | descending | ascending);
        while (available != 0) {
            const std::uint32_t column_bit = available & (~available + std::uint32_t{1});
            available ^= column_bit;

            count(row + 1, columns | column_bit, (descending | column_bit) << 1, (ascending | column_bit) >> 1);
        }
    }
};

}  // namespace

class Solution {
public:
    auto totalNQueens(int n) -> int {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        const auto board_size = static_cast<std::size_t>(n);
        QueenCounter counter{
            .board_size = board_size,
            .all_columns = (std::uint32_t{1} << board_size) - 1,
        };
        counter.count(0, 0, 0, 0);

        return counter.total;
    }
};
