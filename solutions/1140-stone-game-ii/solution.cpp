#include <algorithm>
#include <cstddef>
#include <vector>

class Solution {
public:
    auto stoneGameII(std::vector<int>& piles) -> int {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        const std::size_t pile_count = piles.size();
        std::vector<int> suffix_sum(pile_count + 1, 0);
        for (std::size_t offset = pile_count; offset > 0; --offset) {
            const std::size_t index = offset - 1;
            suffix_sum[index] = suffix_sum[index + 1] + piles[index];
        }

        // best[index][limit] = most stones the player to move can collect from piles[index...]
        // when at most 2 * limit piles may be taken.
        std::vector<std::vector<int>> best(pile_count + 1, std::vector<int>(pile_count + 2, 0));
        for (std::size_t offset = pile_count; offset > 0; --offset) {
            const std::size_t index = offset - 1;
            for (std::size_t limit = 1; limit <= pile_count; ++limit) {
                int optimal = 0;
                const std::size_t take_limit = std::min(2 * limit, pile_count - index);
                for (std::size_t take = 1; take <= take_limit; ++take) {
                    const std::size_t next_limit = std::max(limit, take);
                    const int candidate = suffix_sum[index] - best[index + take][next_limit];
                    optimal = std::max(optimal, candidate);
                }
                best[index][limit] = optimal;
            }
        }

        return best[0][1];
    }
};
