#include <array>

class Solution {
public:
    auto isUgly(int n) -> bool {  // NOLINT(readability-convert-member-functions-to-static, readability-identifier-length): LeetCode template fixes the non-static member signature and parameter name
        if (n <= 0) {
            return false;
        }

        constexpr std::array<int, 3> ugly_factors{2, 3, 5};
        for (const int factor : ugly_factors) {
            while (n % factor == 0) {
                n /= factor;
            }
        }

        return n == 1;
    }
};
