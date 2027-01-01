#include <algorithm>
#include <cstdlib>
#include <vector>

class Solution {
public:
    auto escapeGhosts(std::vector<std::vector<int>>& ghosts, std::vector<int>& target) -> bool {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        const int target_x = target[0];
        const int target_y = target[1];
        const int own_distance = std::abs(target_x) + std::abs(target_y);

        const auto is_outpaced = [target_x, target_y, own_distance](const std::vector<int>& ghost) -> bool {
            const int ghost_distance = std::abs(ghost[0] - target_x) + std::abs(ghost[1] - target_y);
            return ghost_distance > own_distance;
        };

        return std::ranges::all_of(ghosts, is_outpaced);
    }
};
