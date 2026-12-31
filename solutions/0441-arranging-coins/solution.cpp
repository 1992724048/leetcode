#include <cstdint>

class Solution {
public:
    auto arrangeCoins(int n) -> int {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        const auto total = static_cast<std::int64_t>(n);
        std::int64_t low = 0;
        std::int64_t high = total;

        while (low < high) {
            const std::int64_t middle = low + ((high - low + 1) / 2);
            if (middle * (middle + 1) / 2 <= total) {
                low = middle;
            } else {
                high = middle - 1;
            }
        }

        return static_cast<int>(low);
    }
};
