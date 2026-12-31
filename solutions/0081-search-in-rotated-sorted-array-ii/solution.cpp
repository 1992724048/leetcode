#include <vector>

class Solution {
public:
    auto search(std::vector<int>& nums, int target) -> bool {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        int left = 0;
        int right = static_cast<int>(nums.size()) - 1;

        while (left <= right) {
            const int middle = left + ((right - left) / 2);
            if (nums[middle] == target) {
                return true;
            }

            if (nums[left] == nums[middle] && nums[middle] == nums[right]) {
                ++left;
                --right;
            } else if (nums[left] <= nums[middle]) {
                if (nums[left] <= target && target < nums[middle]) {
                    right = middle - 1;
                } else {
                    left = middle + 1;
                }
            } else {
                if (nums[middle] < target && target <= nums[right]) {
                    left = middle + 1;
                } else {
                    right = middle - 1;
                }
            }
        }

        return false;
    }
};
