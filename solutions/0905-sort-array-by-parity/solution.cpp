#include <algorithm>
#include <vector>

class Solution {
public:
    auto sortArrayByParity(std::vector<int>& nums) -> std::vector<int> {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        std::vector<int> result = nums;
        std::ranges::partition(result, [](int value) -> bool {
            return value % 2 == 0;
        });
        return result;
    }
};
