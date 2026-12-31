#include <algorithm>
#include <cstdint>
#include <utility>
#include <vector>

class Solution {
public:
    auto maxProduct(std::vector<int>& nums) -> int {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        std::int64_t best = nums.front();
        std::int64_t current_max = nums.front();
        std::int64_t current_min = nums.front();

        for (std::size_t i = 1; i < nums.size(); ++i) {
            const std::int64_t value = nums[i];
            if (value < 0) {
                std::swap(current_max, current_min);
            }

            current_max = std::max(current_max * value, value);
            current_min = std::min(current_min * value, value);
            best = std::max(best, current_max);
        }

        return static_cast<int>(best);
    }
};
