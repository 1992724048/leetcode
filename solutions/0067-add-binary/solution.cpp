#include <algorithm>
#include <cstddef>
#include <string>

class Solution {
public:
    auto addBinary(std::string first_binary, std::string second_binary) -> std::string {  // NOLINT(readability-convert-member-functions-to-static,performance-unnecessary-value-param): LeetCode template requires a non-static member function with by-value string parameters
        constexpr char zero_digit = '0';
        constexpr int binary_base = 2;

        std::string reversed_sum;
        reversed_sum.reserve(std::max(first_binary.size(), second_binary.size()) + 1);

        std::size_t remaining_first = first_binary.size();
        std::size_t remaining_second = second_binary.size();
        int carry = 0;

        while (remaining_first > 0 || remaining_second > 0 || carry > 0) {
            int digit_sum = carry;

            if (remaining_first > 0) {
                --remaining_first;
                digit_sum += static_cast<int>(first_binary.at(remaining_first) - zero_digit);
            }

            if (remaining_second > 0) {
                --remaining_second;
                digit_sum += static_cast<int>(second_binary.at(remaining_second) - zero_digit);
            }

            reversed_sum.push_back(static_cast<char>(zero_digit + (digit_sum % binary_base)));
            carry = digit_sum / binary_base;
        }

        std::ranges::reverse(reversed_sum);
        return reversed_sum;
    }
};
