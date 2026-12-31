#include <cstddef>
#include <utility>
#include <vector>

class Solution {
public:
    void sortColors(std::vector<int>& nums) {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        constexpr int red_color = 0;
        constexpr int blue_color = 2;

        std::size_t red_boundary = 0;
        std::size_t current = 0;
        std::size_t blue_boundary = nums.size();

        while (current < blue_boundary) {
            if (nums[current] == red_color) {
                std::swap(nums[red_boundary], nums[current]);
                ++red_boundary;
                ++current;
            } else if (nums[current] == blue_color) {
                --blue_boundary;
                std::swap(nums[current], nums[blue_boundary]);
            } else {
                ++current;
            }
        }
    }
};
