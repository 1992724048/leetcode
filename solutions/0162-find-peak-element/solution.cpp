#include <cstddef>
#include <vector>

class Solution {
public:
    auto findPeakElement(std::vector<int>& nums) -> int {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        std::size_t left = 0;
        std::size_t right = nums.size() - 1;

        while (left < right) {
            const std::size_t middle = left + ((right - left) / 2);
            if (nums[middle] < nums[middle + 1]) {
                left = middle + 1;
            } else {
                right = middle;
            }
        }

        return static_cast<int>(left);
    }
};
