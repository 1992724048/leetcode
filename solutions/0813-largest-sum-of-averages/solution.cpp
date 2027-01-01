#include <algorithm>
#include <cstddef>
#include <limits>
#include <vector>

class Solution {
public:
    auto largestSumOfAverages(std::vector<int>& nums, int k) -> double {  // NOLINT(readability-convert-member-functions-to-static, readability-identifier-length): LeetCode template requires a non-static member function and fixes the parameter name
        const std::size_t count = nums.size();
        const std::size_t group_limit = std::min(static_cast<std::size_t>(k), count);
        std::vector<double> prefix(count + 1, 0.0);
        for (std::size_t index = 0; index < count; ++index) {
            prefix[index + 1] = prefix[index] + static_cast<double>(nums[index]);
        }

        const double unreachable = -std::numeric_limits<double>::infinity();
        std::vector<std::vector<double>> best(group_limit + 1, std::vector<double>(count + 1, unreachable));
        best[0][0] = 0.0;

        for (std::size_t groups = 1; groups <= group_limit; ++groups) {
            for (std::size_t end = groups; end <= count; ++end) {
                for (std::size_t split = groups - 1; split < end; ++split) {
                    const double average = (prefix[end] - prefix[split]) / static_cast<double>(end - split);
                    best[groups][end] = std::max(best[groups][end], best[groups - 1][split] + average);
                }
            }
        }

        return best[group_limit][count];
    }
};
