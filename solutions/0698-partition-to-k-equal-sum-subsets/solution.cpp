#include <cstddef>
#include <numeric>
#include <vector>

class Solution {
public:
    auto canPartitionKSubsets(std::vector<int>& nums, int k) -> bool {  // NOLINT(readability-convert-member-functions-to-static,readability-identifier-length): LeetCode template fixes the non-static member signature and parameter name k
        const int total = std::accumulate(nums.begin(), nums.end(), 0);
        if (k <= 0 || total % k != 0) {
            return false;
        }

        const int target = total / k;
        if (target <= 0) {
            return false;
        }

        const int count = static_cast<int>(nums.size());
        const int full_mask = (1 << count) - 1;
        const int state_count = 1 << count;
        std::vector<int> remainder(static_cast<std::size_t>(state_count), -1);
        remainder[0] = 0;

        for (int mask = 0; mask <= full_mask; ++mask) {
            if (remainder[mask] < 0) {
                continue;
            }

            for (int index = 0; index < count; ++index) {
                const int bit = 1 << index;
                if ((mask & bit) != 0) {
                    continue;
                }

                const int next_sum = remainder[mask] + nums[index];
                if (next_sum <= target) {
                    remainder[mask | bit] = next_sum % target;
                }
            }
        }

        return remainder[full_mask] == 0;
    }
};
