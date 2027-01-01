#include <numeric>

class Solution {
public:
    auto mirrorReflection(int width, int height) -> int {  // NOLINT(readability-convert-member-functions-to-static,bugprone-easily-swappable-parameters,readability-identifier-length): LeetCode template fixes the parameters p and q
        const int common = std::gcd(width, height);
        const int reduced_width = width / common;
        const int reduced_height = height / common;
        if (reduced_width % 2 == 0) {
            return 2;
        }
        if (reduced_height % 2 == 0) {
            return 0;
        }

        return 1;
    }
};
