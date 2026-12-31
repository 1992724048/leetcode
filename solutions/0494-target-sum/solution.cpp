#include <cstddef>
#include <cstdlib>
#include <vector>

class Solution {
public:
    auto findTargetSumWays(std::vector<int>& nums, int target) -> int {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        int total = 0;
        for (const int value : nums) {
            total += value;
        }

        if (std::abs(target) > total) {
            return 0;
        }

        const int shifted = total + target;
        if (shifted % 2 != 0) {
            return 0;
        }

        const int wanted = shifted / 2;
        std::vector<int> ways(static_cast<std::size_t>(wanted) + 1, 0);
        ways.at(0) = 1;
        for (const int value : nums) {
            for (int sum = wanted; sum >= value; --sum) {
                ways.at(static_cast<std::size_t>(sum)) += ways.at(static_cast<std::size_t>(sum - value));
            }
        }

        return ways.at(static_cast<std::size_t>(wanted));
    }
};
