#include <cstddef>
#include <vector>

namespace {

constexpr std::size_t layer_width = 2;

}  // namespace

class Solution {
public:
    auto generateMatrix(int n) -> std::vector<std::vector<int>> {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        const auto size = static_cast<std::size_t>(n);
        std::vector<std::vector<int>> matrix(size, std::vector<int>(size));
        const std::size_t layer_count = (size + 1) / layer_width;

        int next_value = 1;
        for (std::size_t layer = 0; layer < layer_count; ++layer) {
            const std::size_t top = layer;
            const std::size_t bottom = size - 1 - layer;
            const std::size_t left = layer;
            const std::size_t right = size - 1 - layer;

            for (std::size_t column = left; column <= right; ++column) {
                matrix.at(top).at(column) = next_value;
                ++next_value;
            }

            for (std::size_t row = top + 1; row <= bottom; ++row) {
                matrix.at(row).at(right) = next_value;
                ++next_value;
            }

            if (top < bottom) {
                for (std::size_t column = right; column > left; --column) {
                    matrix.at(bottom).at(column - 1) = next_value;
                    ++next_value;
                }
            }

            if (left < right) {
                for (std::size_t row = bottom; row > top + 1; --row) {
                    matrix.at(row - 1).at(left) = next_value;
                    ++next_value;
                }
            }
        }

        return matrix;
    }
};
