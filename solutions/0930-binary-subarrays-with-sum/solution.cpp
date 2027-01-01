#include <cstddef>
#include <vector>

class Solution {
public:
    auto numSubarraysWithSum(std::vector<int>& nums, int goal) -> int {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        const std::size_t length = nums.size();
        std::vector<int> prefix_count(length + 1, 0);
        prefix_count[0] = 1;
        int prefix_sum = 0;
        int result = 0;

        for (const int value : nums) {
            prefix_sum += value;
            if (prefix_sum >= goal) {
                result += prefix_count[static_cast<std::size_t>(prefix_sum - goal)];
            }
            ++prefix_count[static_cast<std::size_t>(prefix_sum)];
        }

        return result;
    }
};
