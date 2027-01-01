#include <algorithm>
#include <cstddef>
#include <limits>
#include <vector>

class Solution {
public:
    auto minSwap(std::vector<int>& nums1, std::vector<int>& nums2) -> int {  // NOLINT(readability-convert-member-functions-to-static,performance-unnecessary-value-param): LeetCode template fixes the non-static member signature and parameter types
        constexpr int unreachable = std::numeric_limits<int>::max() / 2;

        const std::size_t length = nums1.size();
        int keep_cost = 0;
        int swap_cost = 1;

        for (std::size_t index = 1; index < length; ++index) {
            const std::size_t previous = index - 1;
            int next_keep = unreachable;
            int next_swap = unreachable;

            if (nums1[previous] < nums1[index] && nums2[previous] < nums2[index]) {
                next_keep = std::min(next_keep, keep_cost);
                next_swap = std::min(next_swap, swap_cost + 1);
            }
            if (nums2[previous] < nums1[index] && nums1[previous] < nums2[index]) {
                next_keep = std::min(next_keep, swap_cost);
                next_swap = std::min(next_swap, keep_cost + 1);
            }

            keep_cost = next_keep;
            swap_cost = next_swap;
        }

        return std::min(keep_cost, swap_cost);
    }
};
