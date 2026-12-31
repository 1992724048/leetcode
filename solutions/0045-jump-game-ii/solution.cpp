#include <algorithm>
#include <cstddef>
#include <vector>

class Solution {
public:
    auto jump(std::vector<int>& nums) -> int {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        const auto count = static_cast<int>(nums.size());
        int jumps = 0;
        int current_end = 0;
        int farthest = 0;

        for (int index = 0; index < count - 1; ++index) {
            farthest = std::max(farthest, index + nums.at(static_cast<std::size_t>(index)));
            if (index == current_end) {
                ++jumps;
                current_end = farthest;
            }
        }

        return jumps;
    }
};
