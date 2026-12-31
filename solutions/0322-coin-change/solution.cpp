#include <algorithm>
#include <cstddef>
#include <vector>

class Solution {
public:
    auto coinChange(std::vector<int>& coins, int amount) -> int {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        const int unreachable = amount + 1;
        std::vector<int> fewest(static_cast<std::size_t>(amount) + 1, unreachable);
        fewest[0] = 0;
        for (const int coin : coins) {
            for (int total = coin; total <= amount; ++total) {
                const int candidate = fewest[static_cast<std::size_t>(total - coin)] + 1;
                int& current = fewest[static_cast<std::size_t>(total)];
                current = std::min(current, candidate);
            }
        }

        const int answer = fewest[static_cast<std::size_t>(amount)];
        return answer > amount ? -1 : answer;
    }
};
