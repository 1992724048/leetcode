#include <algorithm>
#include <cstddef>
#include <vector>

class Solution {
public:
    auto maxCoins(std::vector<int>& nums) -> int {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        const std::size_t count = nums.size();
        const std::size_t total = count + 2;
        std::vector<int> values(total, 1);
        for (std::size_t index = 0; index < count; ++index) {
            values[index + 1] = nums[index];
        }

        std::vector<std::vector<int>> best_coins(total, std::vector<int>(total, 0));
        for (std::size_t span = 2; span < total; ++span) {
            for (std::size_t left = 0; left + span < total; ++left) {
                const std::size_t right = left + span;
                int best = 0;
                for (std::size_t last = left + 1; last < right; ++last) {
                    const int candidate = best_coins[left][last] + best_coins[last][right]
                        + (values[left] * values[last] * values[right]);
                    best = std::max(best, candidate);
                }
                best_coins[left][right] = best;
            }
        }

        return best_coins[0][total - 1];
    }
};
