#include <cstddef>
#include <vector>

class Solution {
public:
    auto isIdealPermutation(std::vector<int>& nums) -> bool {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        for (std::size_t index = 0; index < nums.size(); ++index) {
            const int offset = nums[index] - static_cast<int>(index);
            if (offset < -1 || offset > 1) {
                return false;
            }
        }

        return true;
    }
};
