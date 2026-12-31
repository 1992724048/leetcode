#include <algorithm>
#include <vector>

class Solution {
public:
    auto rotate(std::vector<int>& nums, int k) -> void {  // NOLINT(readability-convert-member-functions-to-static,readability-identifier-length): LeetCode template requires a non-static member function and parameter name k
        const auto length = static_cast<int>(nums.size());
        const int steps = k % length;

        std::ranges::reverse(nums);
        std::ranges::reverse(nums.begin(), nums.begin() + steps);
        std::ranges::reverse(nums.begin() + steps, nums.end());
    }
};
