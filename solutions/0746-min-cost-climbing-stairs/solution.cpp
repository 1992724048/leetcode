#include <algorithm>
#include <cstddef>
#include <vector>

class Solution {
public:
    auto minCostClimbingStairs(std::vector<int>& cost) -> int {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        int two_steps_back = cost[0];
        int one_step_back = cost[1];
        for (std::size_t step = 2; step < cost.size(); ++step) {
            const int current = std::min(two_steps_back, one_step_back) + cost[step];
            two_steps_back = one_step_back;
            one_step_back = current;
        }

        return std::min(two_steps_back, one_step_back);
    }
};
