#include <algorithm>
#include <cstddef>
#include <functional>
#include <vector>

class Solution {
public:
    auto largestPerimeter(std::vector<int>& nums) -> int {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        std::ranges::sort(nums, std::greater<>());

        for (std::size_t i = 0; i + 2 < nums.size(); ++i) {
            const long long longest = nums[i];
            const long long second = nums[i + 1];
            const long long third = nums[i + 2];
            if (second + third > longest) {
                return static_cast<int>(longest + second + third);
            }
        }

        return 0;
    }
};
