#include <algorithm>
#include <cstddef>
#include <vector>

class Solution {
public:
    auto arrayPairSum(std::vector<int>& nums) -> int {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        std::ranges::sort(nums);

        int total = 0;
        for (std::size_t index = 0; index < nums.size(); index += 2) {
            total += nums.at(index);
        }

        return total;
    }
};
