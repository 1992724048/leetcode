#include <cstddef>
#include <string>

class Solution {
public:
    auto monotoneIncreasingDigits(int n) -> int {  // NOLINT(readability-convert-member-functions-to-static,readability-identifier-length): LeetCode template requires a non-static member function and fixes the parameter name n
        constexpr int single_digit_limit = 10;
        if (n < single_digit_limit) {
            return n;
        }

        std::string digits = std::to_string(n);
        for (std::size_t index = digits.size() - 1; index > 0; --index) {
            if (digits[index - 1] > digits[index]) {
                --digits[index - 1];
                for (std::size_t tail = index; tail < digits.size(); ++tail) {
                    digits[tail] = '9';
                }
            }
        }

        return std::stoi(digits);
    }
};
