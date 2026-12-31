#include <cstddef>
#include <vector>

class Solution {
public:
    auto findDuplicate(std::vector<int>& nums) -> int {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        int slow = nums[0];
        int fast = nums[static_cast<std::size_t>(nums[0])];

        while (slow != fast) {
            slow = nums[static_cast<std::size_t>(slow)];
            fast = nums[static_cast<std::size_t>(nums[static_cast<std::size_t>(fast)])];
        }

        slow = 0;
        while (slow != fast) {
            slow = nums[static_cast<std::size_t>(slow)];
            fast = nums[static_cast<std::size_t>(fast)];
        }

        return slow;
    }
};
