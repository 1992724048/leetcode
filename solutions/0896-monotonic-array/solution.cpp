#include <algorithm>
#include <functional>
#include <vector>

class Solution {
public:
    auto isMonotonic(std::vector<int>& nums) -> bool {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        return std::ranges::is_sorted(nums) || std::ranges::is_sorted(nums, std::greater<>{});
    }
};
