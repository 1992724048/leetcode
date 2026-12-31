#include <array>
#include <cstddef>
#include <string>

namespace {

struct RomanDigit {
    char symbol;
    int value;
};

constexpr std::array<RomanDigit, 7> ROMAN_DIGITS = {{
    RomanDigit{.symbol = 'I', .value = 1},
    RomanDigit{.symbol = 'V', .value = 5},
    RomanDigit{.symbol = 'X', .value = 10},
    RomanDigit{.symbol = 'L', .value = 50},
    RomanDigit{.symbol = 'C', .value = 100},
    RomanDigit{.symbol = 'D', .value = 500},
    RomanDigit{.symbol = 'M', .value = 1000},
}};

auto roman_value(const char symbol) -> int {
    for (const auto& digit : ROMAN_DIGITS) {
        if (digit.symbol == symbol) {
            return digit.value;
        }
    }

    return 0;
}

}  // namespace

class Solution {
public:
    auto romanToInt(std::string roman) -> int {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        int total = 0;

        for (std::size_t index = 0; index < roman.size(); ++index) {
            const int current = roman_value(roman[index]);
            const bool followed_by_larger = index + 1 < roman.size() && current < roman_value(roman[index + 1]);
            if (followed_by_larger) {
                total -= current;
            } else {
                total += current;
            }
        }

        return total;
    }
};
