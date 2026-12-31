#include <algorithm>
#include <cstddef>
#include <limits>
#include <vector>

class Solution {
public:
    auto getMoneyAmount(int n) -> int {  // NOLINT(readability-convert-member-functions-to-static, readability-identifier-length): LeetCode template fixes the non-static member signature and parameter name
        const auto side = static_cast<std::size_t>(n) + 2;
        std::vector<std::vector<int>> min_cost(side, std::vector<int>(side, 0));

        for (int length = 2; length <= n; ++length) {
            for (int left = 1; left + length - 1 <= n; ++left) {
                const int right = left + length - 1;
                int best_guess = std::numeric_limits<int>::max();
                for (int pivot = left; pivot <= right; ++pivot) {
                    const int worst_branch = std::max(min_cost[left][pivot - 1], min_cost[pivot + 1][right]);
                    best_guess = std::min(best_guess, pivot + worst_branch);
                }

                min_cost[left][right] = best_guess;
            }
        }

        return min_cost[1][n];
    }
};
