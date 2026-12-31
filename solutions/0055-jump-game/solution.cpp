#include <algorithm>
#include <cstddef>
#include <vector>

class Solution {
public:
    auto canJump(std::vector<int>& nums) -> bool {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        const std::size_t last_index = nums.size() - 1;
        std::size_t farthest_reachable = 0;

        for (std::size_t index = 0; index <= last_index; ++index) {
            if (index > farthest_reachable) {
                return false;
            }

            const auto jump_length = static_cast<std::size_t>(nums.at(index));
            farthest_reachable = std::max(farthest_reachable, index + jump_length);
        }

        return true;
    }
};
