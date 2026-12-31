#include <cstddef>
#include <vector>

class Solution {
public:
    auto singleNonDuplicate(std::vector<int>& nums) -> int {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        int left = 0;
        int right = static_cast<int>(nums.size()) - 1;

        while (left < right) {
            const int mid = left + ((right - left) / 2);
            const int pair_index = mid ^ 1;
            const int mid_value = nums.at(static_cast<std::size_t>(mid));
            const int pair_value = nums.at(static_cast<std::size_t>(pair_index));

            if (mid_value == pair_value) {
                left = mid + 1;
            } else {
                right = mid;
            }
        }

        return nums.at(static_cast<std::size_t>(left));
    }
};
