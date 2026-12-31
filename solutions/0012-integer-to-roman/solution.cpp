#include <array>
#include <string>
#include <string_view>

namespace {

struct RomanSymbol {
    int value;
    std::string_view symbol;
};

constexpr std::array<RomanSymbol, 13> ROMAN_SYMBOLS = {{
    RomanSymbol{.value = 1000, .symbol = "M"},
    RomanSymbol{.value = 900, .symbol = "CM"},
    RomanSymbol{.value = 500, .symbol = "D"},
    RomanSymbol{.value = 400, .symbol = "CD"},
    RomanSymbol{.value = 100, .symbol = "C"},
    RomanSymbol{.value = 90, .symbol = "XC"},
    RomanSymbol{.value = 50, .symbol = "L"},
    RomanSymbol{.value = 40, .symbol = "XL"},
    RomanSymbol{.value = 10, .symbol = "X"},
    RomanSymbol{.value = 9, .symbol = "IX"},
    RomanSymbol{.value = 5, .symbol = "V"},
    RomanSymbol{.value = 4, .symbol = "IV"},
    RomanSymbol{.value = 1, .symbol = "I"},
}};

}  // namespace

class Solution {
public:
    auto intToRoman(int num) -> std::string {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        std::string roman;

        for (const auto& [value, symbol] : ROMAN_SYMBOLS) {
            while (num >= value) {
                roman.append(symbol);
                num -= value;
            }
        }

        return roman;
    }
};
