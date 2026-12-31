#include <algorithm>
#include <cstddef>
#include <vector>

namespace {

constexpr std::size_t triangle_size = 3;

}  // namespace

class Solution {
public:
    auto triangleNumber(std::vector<int>& nums) -> int {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        if (nums.size() < triangle_size) {
            return 0;
        }

        std::ranges::sort(nums);
        int count = 0;

        for (std::size_t largest = nums.size() - 1; largest >= triangle_size - 1; --largest) {
            std::size_t left = 0;
            std::size_t right = largest - 1;

            while (left < right) {
                if (nums.at(left) + nums.at(right) > nums.at(largest)) {
                    count += static_cast<int>(right - left);
                    --right;
                } else {
                    ++left;
                }
            }
        }

        return count;
    }
};
