#include <algorithm>
#include <cstddef>
#include <vector>

class Solution {
public:
    auto maxArea(std::vector<int>& height) -> int {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        std::size_t left = 0;
        std::size_t right = height.size() - 1;
        int best_area = 0;

        while (left < right) {
            const int width = static_cast<int>(right - left);
            const int min_height = std::min(height[left], height[right]);
            best_area = std::max(best_area, width * min_height);

            if (height[left] < height[right]) {
                ++left;
            } else {
                --right;
            }
        }

        return best_area;
    }
};
