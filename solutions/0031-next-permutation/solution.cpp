#include <algorithm>
#include <cstddef>
#include <vector>

class Solution {
public:
    auto nextPermutation(std::vector<int>& nums) -> void {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        const std::size_t count = nums.size();
        if (count < 2) {
            return;
        }

        std::size_t pivot = count - 1;
        while (pivot > 0 && nums[pivot - 1] >= nums[pivot]) {
            --pivot;
        }

        if (pivot == 0) {
            std::ranges::reverse(nums);
            return;
        }

        const std::size_t pivot_index = pivot - 1;
        std::size_t successor = count - 1;
        while (nums[successor] <= nums[pivot_index]) {
            --successor;
        }

        std::swap(nums[pivot_index], nums[successor]);
        std::ranges::reverse(nums.begin() + static_cast<std::ptrdiff_t>(pivot), nums.end());
    }
};
