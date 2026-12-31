#include <cstdint>
#include <cstdlib>
#include <limits>

class Solution {
public:
    auto divide(int dividend, int divisor) -> int {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        if (dividend == std::numeric_limits<int>::min() && divisor == -1) {
            return std::numeric_limits<int>::max();
        }

        const bool negative_result = (dividend < 0) != (divisor < 0);
        std::int64_t remaining = std::abs(static_cast<std::int64_t>(dividend));
        const std::int64_t abs_divisor = std::abs(static_cast<std::int64_t>(divisor));
        std::int64_t quotient = 0;

        while (remaining >= abs_divisor) {
            std::int64_t shifted = abs_divisor;
            std::int64_t multiplier = 1;
            while (shifted + shifted <= remaining) {
                shifted += shifted;
                multiplier += multiplier;
            }

            remaining -= shifted;
            quotient += multiplier;
        }

        return static_cast<int>(negative_result ? -quotient : quotient);
    }
};
