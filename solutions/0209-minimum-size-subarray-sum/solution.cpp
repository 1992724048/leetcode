#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <vector>

class Solution {
public:
    auto minSubArrayLen(int target, std::vector<int>& nums) -> int {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        constexpr int missing_length = std::numeric_limits<int>::max();
        const std::int64_t target_sum = target;
        int best_length = missing_length;
        std::int64_t window_sum = 0;
        std::size_t left = 0;

        for (std::size_t right = 0; right < nums.size(); ++right) {
            window_sum += nums[right];
            while (window_sum >= target_sum) {
                const std::size_t window_length = right - left + 1;
                best_length = std::min(best_length, static_cast<int>(window_length));
                window_sum -= nums[left];
                ++left;
            }
        }

        return best_length == missing_length ? 0 : best_length;
    }
};
