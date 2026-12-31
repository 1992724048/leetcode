#include <algorithm>
#include <cstddef>
#include <vector>

class Solution {
public:
    auto searchInsert(std::vector<int>& nums, int target) -> int {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        const auto position = std::ranges::lower_bound(nums, target);
        return static_cast<int>(position - nums.begin());
    }
};
