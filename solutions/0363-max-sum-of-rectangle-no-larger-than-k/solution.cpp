#include <algorithm>
#include <cstddef>
#include <limits>
#include <vector>

namespace {

auto max_subarray_at_most(const std::vector<int>& values, const int limit, std::vector<int>& sorted_prefix) -> int {
    auto begin = sorted_prefix.begin();
    sorted_prefix[0] = 0;
    std::size_t size = 1;

    int running_sum = 0;
    int best = std::numeric_limits<int>::min();
    for (const int value : values) {
        running_sum += value;
        const auto end = begin + static_cast<std::ptrdiff_t>(size);
        const auto candidate = std::lower_bound(begin, end, running_sum - limit);
        if (candidate != end) {
            best = std::max(best, running_sum - *candidate);
            if (best == limit) {
                return best;
            }
        }

        const auto insert_pos = std::upper_bound(begin, end, running_sum);
        std::move_backward(insert_pos, end, end + 1);
        *insert_pos = running_sum;
        ++size;
    }

    return best;
}

}  // namespace

class Solution {
public:
    auto maxSumSubmatrix(std::vector<std::vector<int>>& matrix, int k) -> int {  // NOLINT(readability-convert-member-functions-to-static,readability-identifier-length): LeetCode template fixes the non-static member signature and parameter name
        const std::size_t rows = matrix.size();
        const std::size_t cols = matrix.front().size();

        std::vector<std::vector<int>> transposed;
        const std::vector<std::vector<int>>* grid = &matrix;
        if (rows > cols) {
            transposed.assign(cols, std::vector<int>(rows, 0));
            for (std::size_t row = 0; row < rows; ++row) {
                for (std::size_t col = 0; col < cols; ++col) {
                    transposed[col][row] = matrix[row][col];
                }
            }

            grid = &transposed;
        }

        const std::size_t outer = grid->size();
        const std::size_t inner = grid->front().size();
        std::vector<int> column_sums(inner, 0);
        std::vector<int> sorted_prefix(inner + 1, 0);
        int best = std::numeric_limits<int>::min();
        for (std::size_t top = 0; top < outer; ++top) {
            std::ranges::fill(column_sums, 0);
            for (std::size_t bottom = top; bottom < outer; ++bottom) {
                const std::vector<int>& row_values = (*grid)[bottom];
                int best_ending = 0;
                int max_here = std::numeric_limits<int>::min();
                for (std::size_t col = 0; col < inner; ++col) {
                    const int sum_value = column_sums[col] + row_values[col];
                    column_sums[col] = sum_value;
                    best_ending = best_ending > 0 ? best_ending + sum_value : sum_value;
                    max_here = std::max(max_here, best_ending);
                }

                if (max_here <= k) {
                    best = std::max(best, max_here);
                } else if (max_here > best) {
                    best = std::max(best, max_subarray_at_most(column_sums, k, sorted_prefix));
                }

                if (best == k) {
                    return best;
                }
            }
        }

        return best;
    }
};
