#include <algorithm>
#include <cstddef>
#include <vector>

class Solution {
public:
    auto minFallingPathSum(std::vector<std::vector<int>>& matrix) -> int {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        const std::size_t size = matrix.size();
        std::vector<int> previous = matrix[0];
        std::vector<int> current(size, 0);

        for (std::size_t row = 1; row < size; ++row) {
            for (std::size_t col = 0; col < size; ++col) {
                int best = previous[col];
                if (col > 0) {
                    best = std::min(best, previous[col - 1]);
                }
                if (col + 1 < size) {
                    best = std::min(best, previous[col + 1]);
                }

                current[col] = best + matrix[row][col];
            }

            previous.swap(current);
        }

        return *std::ranges::min_element(previous);
    }
};
