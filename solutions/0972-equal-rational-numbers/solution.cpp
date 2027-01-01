#include <cstddef>
#include <numeric>
#include <string>
#include <string_view>
#include <utility>

namespace {

constexpr long long digit_base = 10;

constexpr auto power_of_ten(const std::size_t exponent) -> long long {
    long long result = 1;
    for (std::size_t i = 0; i < exponent; ++i) {
        result *= digit_base;
    }
    return result;
}

auto parse_digits(const std::string_view text) -> long long {
    long long value = 0;
    for (const char digit : text) {
        value = (value * digit_base) + (digit - '0');
    }
    return value;
}

auto parse_rational(const std::string_view text) -> std::pair<long long, long long> {
    const std::size_t dot = text.find('.');
    const std::string_view integer_part = dot == std::string_view::npos ? text : text.substr(0, dot);
    const long long integer = parse_digits(integer_part);

    long long non_repeating = 0;
    long long repeating = 0;
    std::size_t non_repeating_length = 0;
    std::size_t repeating_length = 0;

    if (dot != std::string_view::npos) {
        const std::string_view fraction = text.substr(dot + 1);
        const std::size_t open = fraction.find('(');
        const std::string_view fixed_part = open == std::string_view::npos ? fraction : fraction.substr(0, open);
        non_repeating = parse_digits(fixed_part);
        non_repeating_length = fixed_part.size();

        if (open != std::string_view::npos) {
            const std::size_t close = fraction.find(')', open);
            const std::string_view cycle_part = fraction.substr(open + 1, close - open - 1);
            repeating = parse_digits(cycle_part);
            repeating_length = cycle_part.size();
        }
    }

    const long long fixed_scale = power_of_ten(non_repeating_length);
    long long numerator = 0;
    long long denominator = 0;
    if (repeating_length == 0) {
        numerator = (integer * fixed_scale) + non_repeating;
        denominator = fixed_scale;
    } else {
        const long long cycle_scale = power_of_ten(repeating_length) - 1;
        denominator = fixed_scale * cycle_scale;
        numerator = (integer * denominator) + (non_repeating * cycle_scale) + repeating;
    }

    const long long divisor = std::gcd(numerator, denominator);
    return {numerator / divisor, denominator / divisor};
}

}  // namespace

class Solution {
public:
    auto isRationalEqual(std::string first, std::string second) -> bool {  // NOLINT(readability-convert-member-functions-to-static,performance-unnecessary-value-param): LeetCode template requires a non-static member function with by-value string parameters
        const auto [first_num, first_den] = parse_rational(first);
        const auto [second_num, second_den] = parse_rational(second);
        return first_num == second_num && first_den == second_den;
    }
};
