#include <algorithm>
#include <cstddef>
#include <utility>
#include <vector>

class Solution {
public:
    auto maxUncrossedLines(std::vector<int>& nums1, std::vector<int>& nums2) -> int {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        const std::size_t cols = nums2.size();
        std::vector<int> previous(cols + 1, 0);

        for (const int first_value : nums1) {
            std::vector<int> current(cols + 1, 0);
            for (std::size_t index = 0; index < cols; ++index) {
                if (first_value == nums2[index]) {
                    current[index + 1] = previous[index] + 1;
                } else {
                    current[index + 1] = std::max(previous[index + 1], current[index]);
                }
            }

            previous = std::move(current);
        }

        return previous[cols];
    }
};
