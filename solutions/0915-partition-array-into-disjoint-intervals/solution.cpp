#include <algorithm>
#include <cstddef>
#include <vector>

class Solution {
public:
    auto partitionDisjoint(std::vector<int>& nums) -> int {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        int left_max = nums[0];
        int current_max = nums[0];
        std::size_t boundary = 0;

        for (std::size_t index = 1; index < nums.size(); ++index) {
            current_max = std::max(current_max, nums[index]);
            if (nums[index] < left_max) {
                left_max = current_max;
                boundary = index;
            }
        }

        return static_cast<int>(boundary) + 1;
    }
};
