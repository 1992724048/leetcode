#include <cstdint>

class Solution {
public:
    auto consecutiveNumbersSum(int n) -> int {  // NOLINT(readability-convert-member-functions-to-static,readability-identifier-length): LeetCode template fixes the non-static member signature and parameter name n
        std::int64_t remaining = n;
        while (remaining % 2 == 0) {
            remaining /= 2;
        }

        int ways = 1;
        for (std::int64_t divisor = 3; divisor * divisor <= remaining; divisor += 2) {
            int exponent = 0;
            while (remaining % divisor == 0) {
                remaining /= divisor;
                ++exponent;
            }
            ways *= exponent + 1;
        }
        if (remaining > 1) {
            ways *= 2;
        }

        return ways;
    }
};
