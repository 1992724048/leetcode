#include <array>
#include <cstddef>
#include <string>
#include <string_view>

namespace {

constexpr std::array<std::string_view, 20> small_numbers{
    "", "One", "Two", "Three", "Four", "Five", "Six", "Seven", "Eight", "Nine",
    "Ten", "Eleven", "Twelve", "Thirteen", "Fourteen", "Fifteen", "Sixteen",
    "Seventeen", "Eighteen", "Nineteen",
};

constexpr std::array<std::string_view, 10> tens_names{
    "", "", "Twenty", "Thirty", "Forty", "Fifty", "Sixty", "Seventy", "Eighty", "Ninety",
};

constexpr int teen_threshold = 20;
constexpr int hundred = 100;
constexpr int tens_base = 10;

auto append_word(std::string& output, const std::string_view word) -> void {
    if (word.empty()) {
        return;
    }

    if (!output.empty()) {
        output += ' ';
    }

    output += word;
}

auto append_below_thousand(std::string& output, const int value) -> void {
    const int hundreds_digit = value / hundred;
    const int remainder = value % hundred;

    if (hundreds_digit > 0) {
        append_word(output, small_numbers.at(static_cast<std::size_t>(hundreds_digit)));
        append_word(output, "Hundred");
    }

    if (remainder < teen_threshold) {
        append_word(output, small_numbers.at(static_cast<std::size_t>(remainder)));
        return;
    }

    append_word(output, tens_names.at(static_cast<std::size_t>(remainder / tens_base)));
    append_word(output, small_numbers.at(static_cast<std::size_t>(remainder % tens_base)));
}

}  // namespace

class Solution {
public:
    auto numberToWords(int num) -> std::string {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template fixes the non-static member signature
        if (num == 0) {
            return "Zero";
        }

        constexpr std::array<int, 4> scale_values{1000000000, 1000000, 1000, 1};
        constexpr std::array<std::string_view, 4> scale_words{"Billion", "Million", "Thousand", ""};

        std::string output;
        for (std::size_t index = 0; index < scale_values.size(); ++index) {
            const int chunk = num / scale_values.at(index);
            num %= scale_values.at(index);
            if (chunk == 0) {
                continue;
            }

            append_below_thousand(output, chunk);
            append_word(output, scale_words.at(index));
        }

        return output;
    }
};
