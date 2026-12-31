#include <algorithm>
#include <cstddef>
#include <vector>

class Solution {
public:
    auto maximumProduct(std::vector<int>& nums) -> int {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        std::ranges::sort(nums);
        const std::size_t count = nums.size();

        const long long largest = static_cast<long long>(nums[count - 1]) * nums[count - 2] * nums[count - 3];
        const long long two_negatives = static_cast<long long>(nums[0]) * nums[1] * nums[count - 1];

        return static_cast<int>(std::max(largest, two_negatives));
    }
};
