#include <cstddef>
#include <vector>

class Solution {
public:
    auto dominantIndex(std::vector<int>& nums) -> int {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        int largest = -1;
        std::size_t largest_index = 0;
        for (std::size_t index = 0; index < nums.size(); ++index) {
            if (nums[index] > largest) {
                largest = nums[index];
                largest_index = index;
            }
        }

        for (std::size_t index = 0; index < nums.size(); ++index) {
            if (index != largest_index && largest < 2 * nums[index]) {
                return -1;
            }
        }

        return static_cast<int>(largest_index);
    }
};
