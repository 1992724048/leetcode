#include <algorithm>
#include <cstddef>
#include <vector>

class Solution {
public:
    auto stoneGame(std::vector<int>& piles) -> bool {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        const std::size_t count = piles.size();
        std::vector<int> advantage(count, 0);

        for (std::size_t offset = 0; offset < count; ++offset) {
            const std::size_t left = count - 1 - offset;
            advantage[left] = piles[left];

            for (std::size_t right = left + 1; right < count; ++right) {
                advantage[right] = std::max(piles[left] - advantage[right], piles[right] - advantage[right - 1]);
            }
        }

        return advantage[count - 1] > 0;
    }
};
