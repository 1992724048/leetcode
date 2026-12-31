#include <cmath>

class Solution {
public:
    auto judgeSquareSum(int c) -> bool {  // NOLINT(readability-convert-member-functions-to-static, readability-identifier-length): LeetCode template requires a non-static member function with this parameter name
        long long low = 0;
        auto high = static_cast<long long>(std::sqrt(static_cast<double>(c)));
        while ((high + 1) * (high + 1) <= c) {
            ++high;
        }
        while (high * high > c) {
            --high;
        }

        while (low <= high) {
            const long long sum = (low * low) + (high * high);
            if (sum == c) {
                return true;
            }
            if (sum < c) {
                ++low;
            } else {
                --high;
            }
        }

        return false;
    }
};
