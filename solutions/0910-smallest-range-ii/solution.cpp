#include <algorithm>
#include <cstddef>
#include <vector>

class Solution {
public:
    auto smallestRangeII(std::vector<int>& nums, int k) -> int {  // NOLINT(readability-convert-member-functions-to-static,readability-identifier-length): LeetCode template requires a non-static member function and fixes the parameter name
        std::ranges::sort(nums);
        int best = nums.back() - nums.front();

        for (std::size_t index = 0; index + 1 < nums.size(); ++index) {
            const int lowest = std::min(nums.front() + k, nums[index + 1] - k);
            const int highest = std::max(nums[index] + k, nums.back() - k);
            best = std::min(best, highest - lowest);
        }

        return best;
    }
};
