#include <algorithm>
#include <cstddef>
#include <utility>
#include <vector>

class Solution {
public:
    auto rotate(std::vector<std::vector<int>>& matrix) -> void {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        const std::size_t size = matrix.size();

        for (std::size_t row = 0; row < size; ++row) {
            for (std::size_t col = row + 1; col < size; ++col) {
                std::swap(matrix[row][col], matrix[col][row]);
            }
        }

        for (auto& current_row : matrix) {
            std::ranges::reverse(current_row);
        }
    }
};
