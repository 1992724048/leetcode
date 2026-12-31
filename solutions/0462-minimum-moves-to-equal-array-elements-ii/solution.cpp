#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <cstdlib>
#include <vector>

class Solution {
public:
    auto minMoves2(std::vector<int>& nums) -> int {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        const std::size_t middle = nums.size() / 2;
        std::nth_element(nums.begin(), nums.begin() + static_cast<std::ptrdiff_t>(middle), nums.end());
        const int median = nums.at(middle);

        std::int64_t moves = 0;
        for (const int value : nums) {
            moves += std::abs(static_cast<std::int64_t>(value) - static_cast<std::int64_t>(median));
        }

        return static_cast<int>(moves);
    }
};
