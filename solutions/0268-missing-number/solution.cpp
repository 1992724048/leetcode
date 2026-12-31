#include <cstddef>
#include <vector>

class Solution {
public:
    auto missingNumber(std::vector<int>& nums) -> int {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template fixes the non-static member signature
        int missing = static_cast<int>(nums.size());
        for (std::size_t index = 0; index < nums.size(); ++index) {
            missing ^= nums[index];
            missing ^= static_cast<int>(index);
        }

        return missing;
    }
};
