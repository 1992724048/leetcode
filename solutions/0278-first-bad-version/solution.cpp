#include <numeric>

class Solution {
public:
    auto firstBadVersion(int n) -> int {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        int low = 1;
        int high = n;

        while (low < high) {
            const int middle = std::midpoint(low, high);
            if (isBadVersion(middle)) {
                high = middle;
            } else {
                low = middle + 1;
            }
        }

        return low;
    }
};
