#include <cstddef>
#include <vector>

class Solution {
public:
    auto plusOne(std::vector<int>& digits) -> std::vector<int> {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        constexpr int max_digit_before_carry = 9;

        for (std::size_t offset = 0; offset < digits.size(); ++offset) {
            const std::size_t index = digits.size() - 1 - offset;
            if (digits.at(index) < max_digit_before_carry) {
                ++digits.at(index);
                return digits;
            }

            digits.at(index) = 0;
        }

        digits.insert(digits.begin(), 1);
        return digits;
    }
};
