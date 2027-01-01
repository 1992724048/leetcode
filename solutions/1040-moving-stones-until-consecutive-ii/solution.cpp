#include <algorithm>
#include <cstddef>
#include <vector>

class Solution {
public:
    auto numMovesStonesII(std::vector<int>& stones) -> std::vector<int> {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        std::ranges::sort(stones);
        const int count = static_cast<int>(stones.size());

        int min_moves = count;
        std::size_t window_end = 0;
        for (std::size_t window_start = 0; window_start < stones.size(); ++window_start) {
            window_end = std::max(window_end, window_start);
            while (window_end + 1 < stones.size() && stones[window_end + 1] - stones[window_start] < count) {
                ++window_end;
            }

            const int inside = static_cast<int>(window_end - window_start) + 1;
            const bool almost_consecutive = inside == count - 1 && stones[window_end] - stones[window_start] == count - 2;
            if (almost_consecutive) {
                min_moves = std::min(min_moves, 2);
            } else {
                min_moves = std::min(min_moves, count - inside);
            }
        }

        const std::size_t last = stones.size() - 1;
        const int max_moves = std::max(stones[last] - stones[1], stones[last - 1] - stones[0]) - (count - 2);
        return {min_moves, max_moves};
    }
};
