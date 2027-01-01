#include <algorithm>
#include <cstddef>
#include <vector>

class Solution {
public:
    auto longestOnes(std::vector<int>& nums, int k) -> int {  // NOLINT(readability-convert-member-functions-to-static,readability-identifier-length): LeetCode template requires a non-static member function and fixes the parameter name
        std::size_t window_left = 0;
        int zero_count = 0;
        std::size_t best_length = 0;

        for (std::size_t window_right = 0; window_right < nums.size(); ++window_right) {
            if (nums[window_right] == 0) {
                ++zero_count;
            }

            while (zero_count > k) {
                if (nums[window_left] == 0) {
                    --zero_count;
                }
                ++window_left;
            }

            best_length = std::max(best_length, window_right - window_left + 1);
        }

        return static_cast<int>(best_length);
    }
};
