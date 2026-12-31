#include <algorithm>
#include <cstddef>
#include <vector>

class Solution {
public:
    auto wiggleSort(std::vector<int>& nums) -> void {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        const std::size_t count = nums.size();
        std::vector<int> sorted = nums;
        std::ranges::sort(sorted);
        const std::size_t smaller_count = (count + 1) / 2;
        for (std::size_t index = 0; index < count; ++index) {
            if (index % 2 == 0) {
                nums[index] = sorted[smaller_count - 1 - (index / 2)];
            } else {
                nums[index] = sorted[count - 1 - (index / 2)];
            }
        }
    }
};
