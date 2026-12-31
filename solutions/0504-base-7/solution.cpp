#include <algorithm>
#include <cstdint>
#include <string>

namespace {

constexpr std::int64_t target_base = 7;

}  // namespace

class Solution {
public:
    auto convertToBase7(int num) -> std::string {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        if (num == 0) {
            return "0";
        }

        const bool negative = num < 0;
        std::int64_t remaining = num;
        if (remaining < 0) {
            remaining = -remaining;
        }

        std::string digits;
        while (remaining > 0) {
            digits.push_back(static_cast<char>('0' + (remaining % target_base)));
            remaining /= target_base;
        }

        if (negative) {
            digits.push_back('-');
        }

        std::ranges::reverse(digits);
        return digits;
    }
};
