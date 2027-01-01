#include <algorithm>

class Solution {
public:
    auto binaryGap(int n) -> int {  // NOLINT(readability-convert-member-functions-to-static, readability-identifier-length): LeetCode template fixes the non-static member signature and parameter name
        auto remaining = static_cast<unsigned int>(n);
        int longest_gap = 0;
        int previous_one = -1;
        int position = 0;

        while (remaining != 0U) {
            if ((remaining & 1U) != 0U) {
                if (previous_one >= 0) {
                    longest_gap = std::max(longest_gap, position - previous_one);
                }
                previous_one = position;
            }
            remaining >>= 1U;
            ++position;
        }

        return longest_gap;
    }
};
