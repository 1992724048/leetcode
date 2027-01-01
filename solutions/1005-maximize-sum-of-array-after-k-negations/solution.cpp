#include <algorithm>
#include <numeric>
#include <vector>

class Solution {
public:
    auto largestSumAfterKNegations(std::vector<int>& nums, int k) -> int {  // NOLINT(readability-convert-member-functions-to-static,readability-identifier-length): LeetCode template requires a non-static member function and fixes the parameter name
        std::ranges::sort(nums);

        for (int& value : nums) {
            if (k == 0 || value >= 0) {
                break;
            }
            value = -value;
            --k;
        }

        if (k % 2 == 1) {
            const auto smallest = std::ranges::min_element(nums);
            *smallest = -(*smallest);
        }

        return std::accumulate(nums.begin(), nums.end(), 0);
    }
};
