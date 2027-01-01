#include <algorithm>
#include <cstddef>
#include <vector>

class Solution {
public:
    auto addToArrayForm(std::vector<int>& num, int k) -> std::vector<int> {  // NOLINT(readability-convert-member-functions-to-static,readability-identifier-length): LeetCode template requires a non-static member function and fixes the parameter name
        constexpr int digit_base = 10;

        std::vector<int> digits;
        int carry = k;
        auto index = static_cast<std::ptrdiff_t>(num.size()) - 1;

        while (index >= 0 || carry > 0) {
            if (index >= 0) {
                carry += num[static_cast<std::size_t>(index)];
                --index;
            }
            digits.push_back(carry % digit_base);
            carry /= digit_base;
        }

        std::ranges::reverse(digits);
        return digits;
    }
};
