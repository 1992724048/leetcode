#include <cstddef>
#include <numeric>
#include <vector>

class Solution {
public:
    auto pivotIndex(std::vector<int>& nums) -> int {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        const int total = std::accumulate(nums.begin(), nums.end(), 0);
        int prefix_sum = 0;
        for (std::size_t index = 0; index < nums.size(); ++index) {
            if (prefix_sum == total - prefix_sum - nums[index]) {
                return static_cast<int>(index);
            }

            prefix_sum += nums[index];
        }

        return -1;
    }
};
