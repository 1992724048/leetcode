#include <algorithm>
#include <cstddef>
#include <vector>

class Solution {
public:
    auto wiggleMaxLength(std::vector<int>& nums) -> int {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        if (nums.size() < 2) {
            return static_cast<int>(nums.size());
        }

        int longest_increasing = 1;
        int longest_decreasing = 1;
        for (std::size_t index = 1; index < nums.size(); ++index) {
            if (nums[index] > nums[index - 1]) {
                longest_increasing = longest_decreasing + 1;
            } else if (nums[index] < nums[index - 1]) {
                longest_decreasing = longest_increasing + 1;
            }
        }

        return std::max(longest_increasing, longest_decreasing);
    }
};
