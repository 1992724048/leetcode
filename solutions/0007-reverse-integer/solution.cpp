#include <limits>

class Solution {
public:
    auto reverse(int number) -> int {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        constexpr int decimal_base = 10;
        constexpr int max_value = std::numeric_limits<int>::max();
        constexpr int min_value = std::numeric_limits<int>::min();
        constexpr int max_last_digit = max_value % decimal_base;
        constexpr int min_last_digit = min_value % decimal_base;

        int result = 0;

        while (number != 0) {
            const int digit = number % decimal_base;
            number /= decimal_base;

            if (result > max_value / decimal_base || (result == max_value / decimal_base && digit > max_last_digit)) {
                return 0;
            }

            if (result < min_value / decimal_base || (result == min_value / decimal_base && digit < min_last_digit)) {
                return 0;
            }

            result = (result * decimal_base) + digit;
        }

        return result;
    }
};
