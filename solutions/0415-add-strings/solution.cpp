#include <algorithm>
#include <cstddef>
#include <string>

class Solution {
public:
    auto addStrings(std::string left_number, std::string right_number) -> std::string {  // NOLINT(readability-convert-member-functions-to-static,performance-unnecessary-value-param,bugprone-easily-swappable-parameters): LeetCode template requires a non-static member function with two by-value string parameters in this order
        constexpr int decimal_base = 10;
        std::string sum;
        sum.reserve(std::max(left_number.size(), right_number.size()) + 1);

        auto left_index = static_cast<std::ptrdiff_t>(left_number.size()) - 1;
        auto right_index = static_cast<std::ptrdiff_t>(right_number.size()) - 1;
        int carry = 0;
        while (left_index >= 0 || right_index >= 0 || carry != 0) {
            int digit_sum = carry;
            if (left_index >= 0) {
                digit_sum += left_number[static_cast<std::size_t>(left_index)] - '0';
                --left_index;
            }
            if (right_index >= 0) {
                digit_sum += right_number[static_cast<std::size_t>(right_index)] - '0';
                --right_index;
            }

            carry = digit_sum / decimal_base;
            sum.push_back(static_cast<char>('0' + (digit_sum % decimal_base)));
        }

        std::ranges::reverse(sum);
        return sum;
    }
};
