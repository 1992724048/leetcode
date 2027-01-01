#include <string_view>

namespace {

auto is_good_number(int value) -> bool {
    constexpr int decimal_base = 10;
    constexpr std::string_view invalid_digits = "347";
    constexpr std::string_view rotating_digits = "2569";

    bool changed = false;
    while (value > 0) {
        const char digit = static_cast<char>('0' + (value % decimal_base));
        value /= decimal_base;
        if (invalid_digits.find(digit) != std::string_view::npos) {
            return false;
        }
        if (rotating_digits.find(digit) != std::string_view::npos) {
            changed = true;
        }
    }

    return changed;
}

}  // namespace

class Solution {
public:
    auto rotatedDigits(int n) -> int {  // NOLINT(readability-convert-member-functions-to-static,readability-identifier-length): LeetCode template fixes the non-static member signature and short parameter name
        int count = 0;
        for (int value = 1; value <= n; ++value) {
            if (is_good_number(value)) {
                ++count;
            }
        }

        return count;
    }
};
