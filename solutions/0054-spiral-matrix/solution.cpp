#include <algorithm>
#include <cstddef>
#include <vector>

class Solution {
public:
    auto spiralOrder(std::vector<std::vector<int>>& matrix) -> std::vector<int> {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        const std::size_t row_count = matrix.size();
        const std::size_t column_count = matrix.front().size();
        const std::size_t layer_count = (std::min(row_count, column_count) + 1) / 2;

        std::vector<int> order;
        order.reserve(row_count * column_count);

        for (std::size_t layer = 0; layer < layer_count; ++layer) {
            const std::size_t top = layer;
            const std::size_t bottom = row_count - 1 - layer;
            const std::size_t left = layer;
            const std::size_t right = column_count - 1 - layer;

            for (std::size_t column = left; column <= right; ++column) {
                order.push_back(matrix.at(top).at(column));
            }

            for (std::size_t row = top + 1; row <= bottom; ++row) {
                order.push_back(matrix.at(row).at(right));
            }

            if (top < bottom) {
                for (std::size_t column = right; column > left; --column) {
                    order.push_back(matrix.at(bottom).at(column - 1));
                }
            }

            if (left < right) {
                for (std::size_t row = bottom; row > top + 1; --row) {
                    order.push_back(matrix.at(row - 1).at(left));
                }
            }
        }

        return order;
    }
};
