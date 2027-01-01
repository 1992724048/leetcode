#include <algorithm>
#include <cstddef>
#include <vector>

class Solution {
public:
    auto findLength(std::vector<int>& nums1, std::vector<int>& nums2) -> int {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        std::vector<int> common_lengths(nums2.size() + 1, 0);
        int best = 0;
        for (const int first : nums1) {
            for (std::size_t length = nums2.size(); length >= 1; --length) {
                if (first == nums2[length - 1]) {
                    common_lengths[length] = common_lengths[length - 1] + 1;
                    best = std::max(best, common_lengths[length]);
                } else {
                    common_lengths[length] = 0;
                }
            }
        }

        return best;
    }
};
