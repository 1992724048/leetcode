#include <algorithm>
#include <cstddef>
#include <limits>
#include <numeric>
#include <vector>

class Solution {
public:
    auto findMedianSortedArrays(std::vector<int>& nums1, std::vector<int>& nums2) -> double {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        const bool first_is_shorter = nums1.size() <= nums2.size();
        const std::vector<int>& shorter = first_is_shorter ? nums1 : nums2;
        const std::vector<int>& longer = first_is_shorter ? nums2 : nums1;
        const int shorter_len = static_cast<int>(shorter.size());
        const int longer_len = static_cast<int>(longer.size());
        const int left_part_size = (shorter_len + longer_len + 1) / 2;
        constexpr int negative_sentinel = std::numeric_limits<int>::lowest();
        constexpr int positive_sentinel = std::numeric_limits<int>::max();

        int low = 0;
        int high = shorter_len;
        while (low <= high) {
            const int shorter_cut = low + ((high - low) / 2);
            const int longer_cut = left_part_size - shorter_cut;

            const int shorter_left = shorter_cut == 0 ? negative_sentinel : shorter[static_cast<std::size_t>(shorter_cut - 1)];
            const int shorter_right = shorter_cut == shorter_len ? positive_sentinel : shorter[static_cast<std::size_t>(shorter_cut)];
            const int longer_left = longer_cut == 0 ? negative_sentinel : longer[static_cast<std::size_t>(longer_cut - 1)];
            const int longer_right = longer_cut == longer_len ? positive_sentinel : longer[static_cast<std::size_t>(longer_cut)];

            if (shorter_left <= longer_right && longer_left <= shorter_right) {
                if ((shorter_len + longer_len) % 2 == 1) {
                    return static_cast<double>(std::max(shorter_left, longer_left));
                }

                const int left_max = std::max(shorter_left, longer_left);
                const int right_min = std::min(shorter_right, longer_right);
                return std::midpoint(static_cast<double>(left_max), static_cast<double>(right_min));
            }

            if (shorter_left > longer_right) {
                high = shorter_cut - 1;
            } else {
                low = shorter_cut + 1;
            }
        }

        // Unreachable: sorted arrays always have a valid partition; kept for compiler completeness.
        return 0.0;
    }
};
