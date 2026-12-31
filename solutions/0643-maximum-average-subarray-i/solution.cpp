#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <vector>

class Solution {
public:
    auto findMaxAverage(std::vector<int>& nums, int k) -> double {  // NOLINT(readability-convert-member-functions-to-static, readability-identifier-length): LeetCode template requires a non-static member function and parameter name k
        const auto width = static_cast<std::size_t>(k);
        std::int64_t window_sum = 0;
        for (std::size_t index = 0; index < width; ++index) {
            window_sum += nums[index];
        }

        std::int64_t best_sum = window_sum;
        for (std::size_t index = width; index < nums.size(); ++index) {
            window_sum += nums[index] - nums[index - width];
            best_sum = std::max(best_sum, window_sum);
        }

        return static_cast<double>(best_sum) / k;
    }
};
