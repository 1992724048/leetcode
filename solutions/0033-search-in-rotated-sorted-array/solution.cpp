#include <cstddef>
#include <numeric>
#include <vector>

class Solution {
public:
    auto search(std::vector<int>& nums, int target) -> int {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        std::size_t low = 0;
        std::size_t high = nums.size();
        while (low < high) {
            const std::size_t middle = std::midpoint(low, high - 1);
            if (nums[middle] == target) {
                return static_cast<int>(middle);
            }

            if (nums[low] <= nums[middle]) {
                if (nums[low] <= target && target < nums[middle]) {
                    high = middle;
                } else {
                    low = middle + 1;
                }
            } else {
                if (nums[middle] < target && target <= nums[high - 1]) {
                    low = middle + 1;
                } else {
                    high = middle;
                }
            }
        }

        return -1;
    }
};
