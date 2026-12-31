#include <cmath>
#include <limits>

class Solution {
public:
    auto myPow(double base_value, int exponent) -> double {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function with a fixed signature
        if (exponent == 0) {
            return 1.0;
        }

        if (base_value == 0.0) {
            if (exponent > 0) {
                return 0.0;
            }

            return std::numeric_limits<double>::infinity();
        }

        const double log_magnitude = std::log1p(std::fabs(base_value) - 1.0);
        const double magnitude = std::exp(static_cast<double>(exponent) * log_magnitude);

        if (base_value < 0.0 && exponent % 2 != 0) {
            return -magnitude;
        }

        return magnitude;
    }
};
