#include <algorithm>
#include <cstddef>
#include <initializer_list>
#include <vector>

class Solution {
public:
    auto maximalSquare(std::vector<std::vector<char>>& matrix) -> int {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        const std::size_t row_count = matrix.size();
        const std::size_t column_count = matrix.front().size();
        std::vector<int> side_lengths(column_count + 1, 0);
        int max_side = 0;

        for (std::size_t row = 1; row <= row_count; ++row) {
            int diagonal = 0;
            for (std::size_t column = 1; column <= column_count; ++column) {
                const int previous_above = side_lengths[column];
                if (matrix[row - 1][column - 1] == '1') {
                    side_lengths[column] = 1 + std::min({side_lengths[column], side_lengths[column - 1], diagonal});
                    max_side = std::max(max_side, side_lengths[column]);
                } else {
                    side_lengths[column] = 0;
                }

                diagonal = previous_above;
            }
        }

        return max_side * max_side;
    }
};
