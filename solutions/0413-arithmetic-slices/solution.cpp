#include <cstddef>
#include <vector>

class Solution {
public:
    auto numberOfArithmeticSlices(std::vector<int>& nums) -> int {  // NOLINT(readability-convert-member-functions-to-static,readability-non-const-parameter): LeetCode template requires a non-static member function taking a mutable vector by reference
        int total = 0;
        int ending_here = 0;

        for (std::size_t index = 2; index < nums.size(); ++index) {
            if (nums[index] - nums[index - 1] == nums[index - 1] - nums[index - 2]) {
                ++ending_here;
                total += ending_here;
            } else {
                ending_here = 0;
            }
        }

        return total;
    }
};
