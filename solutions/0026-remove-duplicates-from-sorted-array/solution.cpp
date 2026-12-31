#include <cstddef>
#include <vector>

class Solution {
public:
    auto removeDuplicates(std::vector<int>& nums) -> int {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        if (nums.empty()) {
            return 0;
        }

        std::size_t unique_count = 1;
        for (std::size_t index = 1; index < nums.size(); ++index) {
            if (nums[index] != nums[unique_count - 1]) {
                nums[unique_count] = nums[index];
                ++unique_count;
            }
        }

        return static_cast<int>(unique_count);
    }
};
