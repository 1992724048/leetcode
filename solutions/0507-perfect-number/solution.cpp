#include <cstdint>

class Solution {
public:
    auto checkPerfectNumber(int num) -> bool {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        if (num <= 1) {
            return false;
        }

        int divisor_sum = 1;
        for (int divisor = 2; static_cast<std::int64_t>(divisor) * divisor <= num; ++divisor) {
            if (num % divisor != 0) {
                continue;
            }

            divisor_sum += divisor;
            const int paired_divisor = num / divisor;
            if (paired_divisor != divisor) {
                divisor_sum += paired_divisor;
            }
        }

        return divisor_sum == num;
    }
};
