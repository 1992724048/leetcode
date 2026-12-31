#include <algorithm>
#include <cstddef>
#include <vector>

class Solution {
public:
    auto minimumTotal(std::vector<std::vector<int>>& triangle) -> int {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        std::vector<int> best_sums = triangle.back();

        for (std::size_t row = triangle.size() - 1; row > 0; --row) {
            const auto& upper_row = triangle[row - 1];
            for (std::size_t col = 0; col < upper_row.size(); ++col) {
                best_sums[col] = upper_row[col] + std::min(best_sums[col], best_sums[col + 1]);
            }
        }

        return best_sums.front();
    }
};
