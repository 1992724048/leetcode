#include <cstddef>
#include <vector>

class Solution {
public:
    auto checkPossibility(std::vector<int>& nums) -> bool {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        bool used_adjustment = false;
        for (std::size_t index = 1; index < nums.size(); ++index) {
            if (nums[index - 1] <= nums[index]) {
                continue;
            }

            if (used_adjustment) {
                return false;
            }
            used_adjustment = true;

            if (index == 1 || nums[index - 2] <= nums[index]) {
                nums[index - 1] = nums[index];
            } else {
                nums[index] = nums[index - 1];
            }
        }

        return true;
    }
};
