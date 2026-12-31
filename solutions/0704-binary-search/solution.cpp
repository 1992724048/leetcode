#include <algorithm>
#include <vector>

class Solution {
public:
    auto search(std::vector<int>& nums, int target) -> int {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        const auto match = std::ranges::lower_bound(nums, target);
        if (match == nums.end() || *match != target) {
            return -1;
        }

        return static_cast<int>(match - nums.begin());
    }
};
