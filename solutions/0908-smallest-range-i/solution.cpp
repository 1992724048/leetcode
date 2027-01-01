#include <algorithm>
#include <vector>

class Solution {
public:
    auto smallestRangeI(std::vector<int>& nums, int k) -> int {  // NOLINT(readability-convert-member-functions-to-static,readability-identifier-length): LeetCode template requires a non-static member function and fixes the parameter name
        const int lowest = std::ranges::min(nums);
        const int highest = std::ranges::max(nums);
        return std::max(0, highest - lowest - (2 * k));
    }
};
