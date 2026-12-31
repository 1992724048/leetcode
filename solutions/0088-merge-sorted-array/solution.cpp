#include <cstddef>
#include <vector>

class Solution {
public:
    auto merge(std::vector<int>& nums1, int m, std::vector<int>& nums2, int n) -> void {  // NOLINT(readability-convert-member-functions-to-static,readability-identifier-length): LeetCode template fixes the non-static member signature and parameter names
        auto write = static_cast<std::size_t>(m) + static_cast<std::size_t>(n);
        auto left = static_cast<std::size_t>(m);
        auto right = static_cast<std::size_t>(n);

        while (right > 0) {
            --write;
            if (left > 0 && nums1.at(left - 1) > nums2.at(right - 1)) {
                nums1.at(write) = nums1.at(left - 1);
                --left;
            } else {
                nums1.at(write) = nums2.at(right - 1);
                --right;
            }
        }
    }
};
