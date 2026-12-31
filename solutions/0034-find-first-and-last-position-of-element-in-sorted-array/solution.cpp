#include <algorithm>
#include <cstddef>
#include <vector>

class Solution {
public:
    auto searchRange(std::vector<int>& nums, int target) -> std::vector<int> {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        const auto first = std::ranges::lower_bound(nums, target);
        const auto last = std::ranges::upper_bound(nums, target);
        if (first == last) {
            return {-1, -1};
        }

        return {static_cast<int>(first - nums.begin()), static_cast<int>(last - nums.begin()) - 1};
    }
};
