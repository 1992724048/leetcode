#include <cstddef>
#include <cstdint>
#include <vector>

class Solution {
public:
    auto numSubarrayProductLessThanK(std::vector<int>& nums, int k) -> int {  // NOLINT(readability-convert-member-functions-to-static,readability-identifier-length): LeetCode template fixes the non-static member signature and parameter name k
        if (k <= 1) {
            return 0;
        }

        std::int64_t product = 1;
        std::int64_t count = 0;
        std::size_t left = 0;

        for (std::size_t right = 0; right < nums.size(); ++right) {
            product *= nums[right];
            while (product >= k) {
                product /= nums[left];
                ++left;
            }

            count += static_cast<std::int64_t>(right - left + 1);
        }

        return static_cast<int>(count);
    }
};
