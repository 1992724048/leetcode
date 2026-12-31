#include <cstddef>
#include <limits>
#include <string>

class Solution {
public:
    auto myAtoi(std::string text) -> int {  // NOLINT(readability-convert-member-functions-to-static,performance-unnecessary-value-param): LeetCode template requires a non-static member function with a by-value parameter
        constexpr long long decimal_base = 10;
        const std::size_t length = text.size();
        std::size_t index = 0;

        while (index < length && text[index] == ' ') {
            ++index;
        }

        int sign = 1;
        if (index < length && (text[index] == '+' || text[index] == '-')) {
            if (text[index] == '-') {
                sign = -1;
            }
            ++index;
        }

        const long long positive_limit = std::numeric_limits<int>::max();
        const long long negative_limit = -static_cast<long long>(std::numeric_limits<int>::min());
        const long long magnitude_limit = sign > 0 ? positive_limit : negative_limit;

        long long magnitude = 0;
        while (index < length && text[index] >= '0' && text[index] <= '9') {
            magnitude = (magnitude * decimal_base) + (text[index] - '0');
            if (magnitude >= magnitude_limit) {
                magnitude = magnitude_limit;
                break;
            }
            ++index;
        }

        return static_cast<int>(sign * magnitude);
    }
};
