#include <algorithm>
#include <vector>

class Solution {
public:
    auto maxSubarraySumCircular(std::vector<int>& nums) -> int {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        int total = 0;
        int current_max = 0;
        int best_max = nums[0];
        int current_min = 0;
        int best_min = nums[0];

        for (const int value : nums) {
            total += value;
            current_max = std::max(current_max + value, value);
            best_max = std::max(best_max, current_max);
            current_min = std::min(current_min + value, value);
            best_min = std::min(best_min, current_min);
        }

        if (best_max < 0) {
            return best_max;
        }

        return std::max(best_max, total - best_min);
    }
};
