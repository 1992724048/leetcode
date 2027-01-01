#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <vector>

class Solution {
public:
    auto minIncrementForUnique(std::vector<int>& nums) -> int {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        std::ranges::sort(nums);
        std::int64_t moves = 0;

        for (std::size_t index = 1; index < nums.size(); ++index) {
            const int previous = nums[index - 1];
            if (nums[index] <= previous) {
                const int raised = previous + 1;
                moves += static_cast<std::int64_t>(raised - nums[index]);
                nums[index] = raised;
            }
        }

        return static_cast<int>(moves);
    }
};
