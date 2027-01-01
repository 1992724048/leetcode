#include <cstddef>
#include <vector>

class Solution {
public:
    auto minKBitFlips(std::vector<int>& nums, int k) -> int {  // NOLINT(readability-convert-member-functions-to-static,readability-identifier-length): LeetCode template requires a non-static member function and fixes the parameter name
        const std::size_t length = nums.size();
        const auto window = static_cast<std::size_t>(k);

        std::vector<char> flip_starts(length, 0);
        bool active_flip = false;
        int total_flips = 0;

        for (std::size_t index = 0; index < length; ++index) {
            if (index >= window && flip_starts[index - window] != 0) {
                active_flip = !active_flip;
            }

            const bool current_bit = (nums[index] != 0) != active_flip;
            if (!current_bit) {
                if (index + window > length) {
                    return -1;
                }
                flip_starts[index] = 1;
                active_flip = !active_flip;
                ++total_flips;
            }
        }

        return total_flips;
    }
};
