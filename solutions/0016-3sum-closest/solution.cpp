#include <algorithm>
#include <cstddef>
#include <cstdlib>
#include <vector>

class Solution {
public:
    auto threeSumClosest(std::vector<int>& nums, int target) -> int {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        std::ranges::sort(nums);

        const std::size_t count = nums.size();
        int closest = nums[0] + nums[1] + nums[2];

        for (std::size_t first = 0; first + 2 < count; ++first) {
            if (first > 0 && nums[first] == nums[first - 1]) {
                continue;
            }

            std::size_t left = first + 1;
            std::size_t right = count - 1;
            while (left < right) {
                const int sum = nums[first] + nums[left] + nums[right];
                if (sum == target) {
                    return target;
                }

                if (std::abs(sum - target) < std::abs(closest - target)) {
                    closest = sum;
                }

                if (sum < target) {
                    ++left;
                } else {
                    --right;
                }
            }
        }

        return closest;
    }
};
