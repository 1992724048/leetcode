#include <cstddef>
#include <numeric>
#include <vector>

class Solution {
public:
    auto canPartition(std::vector<int>& nums) -> bool {  // NOLINT(readability-convert-member-functions-to-static,readability-non-const-parameter): LeetCode template requires a non-static member function taking a mutable vector by reference
        const auto total = std::accumulate(nums.begin(), nums.end(), 0);
        if (total % 2 != 0) {
            return false;
        }

        const auto target = total / 2;
        std::vector<bool> reachable(static_cast<std::size_t>(target) + 1, false);
        reachable[0] = true;

        for (const int value : nums) {
            for (int partial = target; partial >= value; --partial) {
                if (reachable[static_cast<std::size_t>(partial - value)]) {
                    reachable[static_cast<std::size_t>(partial)] = true;
                }
            }
        }

        return reachable[static_cast<std::size_t>(target)];
    }
};
