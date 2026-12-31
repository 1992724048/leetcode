class Solution {
public:
    auto climbStairs(int n) -> int {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        constexpr int one_step_ways = 1;
        constexpr int two_step_ways = 2;

        if (n <= two_step_ways) {
            return n;
        }

        int ways_two_steps_back = one_step_ways;
        int ways_one_step_back = two_step_ways;

        for (int step = two_step_ways + 1; step <= n; ++step) {
            const int current_ways = ways_one_step_back + ways_two_steps_back;
            ways_two_steps_back = ways_one_step_back;
            ways_one_step_back = current_ways;
        }

        return ways_one_step_back;
    }
};
