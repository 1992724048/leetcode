#include <algorithm>
#include <cstddef>
#include <limits>
#include <set>
#include <vector>

namespace {

auto max_subarray_at_most(const std::vector<int>& values, const int limit) -> int {
    int best = std::numeric_limits<int>::min();
    std::set<int> prefix_sums;
    prefix_sums.insert(0);

    int running_sum = 0;
    for (const int value : values) {
        running_sum += value;
        const auto candidate = prefix_sums.lower_bound(running_sum - limit);
        if (candidate != prefix_sums.end()) {
            best = std::max(best, running_sum - *candidate);
        }

        prefix_sums.insert(running_sum);
    }

    return best;
}

}  // namespace

class Solution {
public:
    auto maxSumSubmatrix(std::vector<std::vector<int>>& matrix, int k) -> int {  // NOLINT(readability-convert-member-functions-to-static,readability-identifier-length): LeetCode template fixes the non-static member signature and parameter name
        const std::size_t rows = matrix.size();
        const std::size_t cols = matrix.front().size();

        std::vector<std::vector<int>> grid;
        if (rows <= cols) {
            grid = matrix;
        } else {
            grid.assign(cols, std::vector<int>(rows, 0));
            for (std::size_t row = 0; row < rows; ++row) {
                for (std::size_t col = 0; col < cols; ++col) {
                    grid[col][row] = matrix[row][col];
                }
            }
        }

        const std::size_t outer = grid.size();
        const std::size_t inner = grid.front().size();
        int best = std::numeric_limits<int>::min();
        for (std::size_t top = 0; top < outer; ++top) {
            std::vector<int> column_sums(inner, 0);
            for (std::size_t bottom = top; bottom < outer; ++bottom) {
                for (std::size_t col = 0; col < inner; ++col) {
                    column_sums[col] += grid[bottom][col];
                }

                best = std::max(best, max_subarray_at_most(column_sums, k));
            }
        }

        return best;
    }
};
