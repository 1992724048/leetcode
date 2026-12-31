#include <cstddef>

class Solution {
public:
    auto bulbSwitch(int n) -> int {  // NOLINT(readability-convert-member-functions-to-static, readability-identifier-length): LeetCode template fixes the non-static member signature and parameter name
        int low = 0;
        int high = n;
        int best = 0;
        while (low <= high) {
            const int middle = low + ((high - low) / 2);
            if (static_cast<long long>(middle) * middle <= n) {
                best = middle;
                low = middle + 1;
            } else {
                high = middle - 1;
            }
        }
        return best;
    }
};
