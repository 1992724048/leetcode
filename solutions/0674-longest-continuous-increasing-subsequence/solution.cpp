#include <algorithm>
#include <cstddef>
#include <vector>

class Solution {
public:
    auto findLengthOfLCIS(std::vector<int>& nums) -> int {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        int best = 1;
        int current = 1;
        for (std::size_t index = 1; index < nums.size(); ++index) {
            if (nums[index - 1] < nums[index]) {
                ++current;
            } else {
                current = 1;
            }
            best = std::max(best, current);
        }

        return best;
    }
};
