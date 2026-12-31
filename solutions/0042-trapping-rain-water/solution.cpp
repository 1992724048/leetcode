#include <algorithm>
#include <cstddef>
#include <vector>

class Solution {
public:
    auto trap(std::vector<int>& height) -> int {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        const auto count = static_cast<int>(height.size());
        if (count < 3) {
            return 0;
        }

        int left = 0;
        int right = count - 1;
        int left_max = height.at(0);
        int right_max = height.at(static_cast<std::size_t>(right));
        int total = 0;

        while (left < right) {
            left_max = std::max(left_max, height.at(static_cast<std::size_t>(left)));
            right_max = std::max(right_max, height.at(static_cast<std::size_t>(right)));
            if (left_max <= right_max) {
                total += left_max - height.at(static_cast<std::size_t>(left));
                ++left;
            } else {
                total += right_max - height.at(static_cast<std::size_t>(right));
                --right;
            }
        }

        return total;
    }
};
