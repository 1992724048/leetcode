#include <cstddef>
#include <vector>

class Solution {
public:
    auto removeElement(std::vector<int>& nums, int val) -> int {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        std::size_t kept = 0;
        for (std::size_t index = 0; index < nums.size(); ++index) {
            if (nums[index] != val) {
                nums[kept] = nums[index];
                ++kept;
            }
        }

        return static_cast<int>(kept);
    }
};
