#include <numeric>

class Solution {
public:
    auto canMeasureWater(int x, int y, int target) -> bool {  // NOLINT(readability-convert-member-functions-to-static,readability-identifier-length,bugprone-easily-swappable-parameters): LeetCode template fixes the non-static member signature, parameter names and order
        if (target > x + y) {
            return false;
        }

        return target % std::gcd(x, y) == 0;
    }
};
