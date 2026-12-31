#include <algorithm>
#include <bit>
#include <cstddef>
#include <limits>
#include <numeric>
#include <vector>

namespace {

auto matrix_gcd(const std::vector<std::vector<int>>& matrix) -> long long {
    unsigned long long common = 0;
    for (const auto& row : matrix) {
        for (const int value : row) {
            const long long signed_value = value;
            const unsigned long long magnitude =
                signed_value < 0 ? static_cast<unsigned long long>(-signed_value) : static_cast<unsigned long long>(signed_value);

            if (magnitude == 0 || magnitude == common) {
                continue;
            }

            if (common == 0) {
                common = magnitude;
                continue;
            }

            if (std::has_single_bit(common)) {
                const unsigned long long low_bit = magnitude & (~magnitude + 1ULL);
                common = std::min(common, low_bit);
            } else {
                common = std::gcd(common, magnitude);
            }

            if (common == 1) {
                return 1;
            }
        }
    }

    return static_cast<long long>(common);
}

auto adjust_limit(const int raw_limit, const long long common) -> int {
    if (common <= 1) {
        return raw_limit;
    }

    const long long remainder = ((static_cast<long long>(raw_limit) % common) + common) % common;
    const long long adjusted = static_cast<long long>(raw_limit) - remainder;
    if (adjusted < std::numeric_limits<int>::min()) {
        return std::numeric_limits<int>::min();
    }

    return static_cast<int>(adjusted);
}

auto max_subarray_nonnegative(const std::vector<int>& values, const int limit) -> int {
    std::size_t left = 0;
    int window_sum = 0;
    int best = std::numeric_limits<int>::min();
    for (std::size_t right = 0; right < values.size(); ++right) {
        window_sum += values[right];
        while (left <= right && window_sum > limit) {
            window_sum -= values[left];
            ++left;
        }

        if (left <= right && window_sum > best) {
            best = window_sum;
            if (best == limit) {
                return best;
            }
        }
    }

    return best;
}

auto max_subarray_nonpositive(const std::vector<int>& values, const int limit, std::vector<int>& prefix) -> int {
    int running_sum = 0;
    prefix[0] = 0;
    for (std::size_t index = 0; index < values.size(); ++index) {
        running_sum += values[index];
        prefix[index + 1] = running_sum;
    }

    std::size_t pointer = 0;
    int best = std::numeric_limits<int>::min();
    for (std::size_t end = 1; end <= values.size(); ++end) {
        const long long threshold = static_cast<long long>(prefix[end]) - limit;
        if (prefix[0] < threshold) {
            continue;
        }

        while (pointer + 1 < end && prefix[pointer + 1] >= threshold) {
            ++pointer;
        }

        const int candidate = prefix[end] - prefix[pointer];
        if (candidate > best) {
            best = candidate;
            if (best == limit) {
                return best;
            }
        }
    }

    return best;
}

auto max_subarray_at_most(const std::vector<int>& values, const int limit, std::vector<int>& sorted_prefix) -> int {
    const int first = values.front();
    int min_value = first;
    int max_value = first;
    for (const int value : values) {
        min_value = std::min(min_value, value);
        max_value = std::max(max_value, value);
    }

    if (min_value >= 0) {
        return max_subarray_nonnegative(values, limit);
    }

    if (max_value <= 0) {
        return max_subarray_nonpositive(values, limit, sorted_prefix);
    }

    sorted_prefix[0] = 0;
    std::size_t size = 1;
    int running_sum = 0;
    int best = std::numeric_limits<int>::min();
    for (const int value : values) {
        running_sum += value;
        const int last = sorted_prefix[size - 1];
        const int target = running_sum - limit;
        const auto begin = sorted_prefix.begin();
        if (last >= target) {
            const auto end = begin + static_cast<std::ptrdiff_t>(size);
            const int candidate = running_sum - *std::lower_bound(begin, end, target);
            if (candidate > best) {
                best = candidate;
                if (best == limit) {
                    return best;
                }
            }
        }

        if (last <= running_sum) {
            sorted_prefix[size] = running_sum;
        } else {
            const auto end = begin + static_cast<std::ptrdiff_t>(size);
            const auto insert_pos = std::upper_bound(begin, end, running_sum);
            std::move_backward(insert_pos, end, end + 1);
            *insert_pos = running_sum;
        }

        ++size;
    }

    return best;
}

auto max_subrectangle_sum(const std::vector<std::vector<int>>& grid, const int limit) -> int {
    const std::size_t outer = grid.size();
    const std::size_t inner = grid.front().size();
    std::vector<int> column_sums(inner, 0);
    std::vector<int> sorted_prefix(inner + 1, 0);
    int best = std::numeric_limits<int>::min();
    for (std::size_t top = 0; top < outer; ++top) {
        std::ranges::fill(column_sums, 0);
        for (std::size_t bottom = top; bottom < outer; ++bottom) {
            const std::vector<int>& row_values = grid[bottom];
            int best_ending = 0;
            int max_here = std::numeric_limits<int>::min();
            for (std::size_t col = 0; col < inner; ++col) {
                const int sum_value = column_sums[col] + row_values[col];
                column_sums[col] = sum_value;
                best_ending = best_ending > 0 ? best_ending + sum_value : sum_value;
                max_here = std::max(max_here, best_ending);
            }

            if (max_here <= limit) {
                best = std::max(best, max_here);
            } else if (max_here > best) {
                best = std::max(best, max_subarray_at_most(column_sums, limit, sorted_prefix));
            }

            if (best == limit) {
                return best;
            }
        }
    }

    return best;
}

}  // namespace

class Solution {
public:
    auto maxSumSubmatrix(std::vector<std::vector<int>>& matrix, int k) -> int {  // NOLINT(readability-convert-member-functions-to-static,readability-identifier-length): LeetCode template fixes the non-static member signature and parameter name
        const std::size_t rows = matrix.size();
        const std::size_t cols = matrix.front().size();

        const long long common = matrix_gcd(matrix);
        if (common == 0) {
            return k >= 0 ? 0 : std::numeric_limits<int>::min();
        }

        // Every rectangle sum is a multiple of `common`, so flooring the limit to that
        // multiple preserves the answer and lets the exact-match exit fire earlier.
        const int limit = adjust_limit(k, common);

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

        return max_subrectangle_sum(*grid, limit);
    }
};
