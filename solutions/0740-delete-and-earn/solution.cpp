#include <algorithm>
#include <cstddef>
#include <vector>

class Solution {
public:
    auto deleteAndEarn(std::vector<int>& nums) -> int {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        const int max_value = *std::ranges::max_element(nums);
        std::vector<int> totals(static_cast<std::size_t>(max_value) + 1, 0);
        for (const int value : nums) {
            totals[static_cast<std::size_t>(value)] += value;
        }

        int skip_previous = 0;
        int take_previous = 0;
        for (int value = 1; value <= max_value; ++value) {
            const int next_take = skip_previous + totals[static_cast<std::size_t>(value)];
            const int next_skip = std::max(skip_previous, take_previous);
            take_previous = next_take;
            skip_previous = next_skip;
        }

        return std::max(skip_previous, take_previous);
    }
};
