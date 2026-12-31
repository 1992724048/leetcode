#include <algorithm>
#include <cstdint>
#include <vector>

class Solution {
public:
    auto minMoves(std::vector<int>& nums) -> int {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        const int minimum = *std::ranges::min_element(nums);
        std::int64_t moves = 0;

        for (const int value : nums) {
            moves += static_cast<std::int64_t>(value) - static_cast<std::int64_t>(minimum);
        }

        return static_cast<int>(moves);
    }
};
