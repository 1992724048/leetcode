#include <algorithm>

class Solution {
public:
    auto findKthNumber(int m, int n, int k) -> int {  // NOLINT(readability-convert-member-functions-to-static, bugprone-easily-swappable-parameters, readability-identifier-length): LeetCode template fixes the non-static signature and parameter names
        if (m > n) {
            std::swap(m, n);
        }

        int low = 1;
        int high = m * n;
        while (low < high) {
            const int middle = low + ((high - low) / 2);
            int count = 0;
            for (int row = 1; row <= m; ++row) {
                count += std::min(n, middle / row);
                if (count >= k) {
                    break;
                }
            }

            if (count >= k) {
                high = middle;
            } else {
                low = middle + 1;
            }
        }

        return low;
    }
};
