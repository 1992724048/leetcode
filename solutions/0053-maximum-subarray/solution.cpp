#include <algorithm>
#include <limits>
#include <vector>

class Solution {
public:
    auto maxSubArray(std::vector<int>& nums) -> int {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        int best_sum = std::numeric_limits<int>::min();
        int current_sum = 0;

        for (const int value : nums) {
            current_sum = std::max(current_sum + value, value);
            best_sum = std::max(best_sum, current_sum);
        }

        return best_sum;
    }
};
