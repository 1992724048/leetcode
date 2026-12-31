#include <cstddef>
#include <vector>

class Solution {
public:
    auto findUnsortedSubarray(std::vector<int>& nums) -> int {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        const std::size_t count = nums.size();
        std::size_t left = count;
        std::size_t right = 0;

        int running_max = nums.at(0);
        for (std::size_t index = 1; index < count; ++index) {
            if (nums.at(index) < running_max) {
                right = index;
            } else {
                running_max = nums.at(index);
            }
        }

        int running_min = nums.at(count - 1);
        for (std::size_t offset = 1; offset < count; ++offset) {
            const std::size_t index = count - 1 - offset;
            if (nums.at(index) > running_min) {
                left = index;
            } else {
                running_min = nums.at(index);
            }
        }

        if (left >= right) {
            return 0;
        }

        return static_cast<int>(right - left + 1);
    }
};
