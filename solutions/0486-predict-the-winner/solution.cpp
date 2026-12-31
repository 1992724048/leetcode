#include <algorithm>
#include <cstddef>
#include <vector>

class Solution {
public:
    auto predictTheWinner(std::vector<int>& nums) -> bool {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        const int count = static_cast<int>(nums.size());
        std::vector<int> advantage(static_cast<std::size_t>(count), 0);

        for (int left = count - 1; left >= 0; --left) {
            advantage[static_cast<std::size_t>(left)] = nums[static_cast<std::size_t>(left)];
            for (int right = left + 1; right < count; ++right) {
                const int take_left = nums[static_cast<std::size_t>(left)] - advantage[static_cast<std::size_t>(right)];
                const int take_right = nums[static_cast<std::size_t>(right)] - advantage[static_cast<std::size_t>(right - 1)];
                advantage[static_cast<std::size_t>(right)] = std::max(take_left, take_right);
            }
        }

        return advantage[static_cast<std::size_t>(count - 1)] >= 0;
    }
};
