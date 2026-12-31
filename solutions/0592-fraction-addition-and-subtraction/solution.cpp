#include <cstddef>
#include <cstdlib>
#include <numeric>
#include <string>

namespace {

constexpr long long decimal_base = 10;

auto parse_number(const std::string& text, std::size_t& position) -> long long {
    long long value = 0;
    while (position < text.size() && text[position] >= '0' && text[position] <= '9') {
        value = (value * decimal_base) + (text[position] - '0');
        ++position;
    }

    return value;
}

}  // namespace

class Solution {
public:
    auto fractionAddition(std::string expression) -> std::string {  // NOLINT(readability-convert-member-functions-to-static,performance-unnecessary-value-param): LeetCode template requires a non-static member function with a by-value parameter
        long long numerator = 0;
        long long denominator = 1;
        int sign = 1;
        std::size_t position = 0;

        if (expression[0] == '-') {
            sign = -1;
            position = 1;
        } else if (expression[0] == '+') {
            position = 1;
        }

        while (position < expression.size()) {
            const long long part_numerator = parse_number(expression, position);
            ++position;
            const long long part_denominator = parse_number(expression, position);

            numerator = (numerator * part_denominator) + ((sign * part_numerator) * denominator);
            denominator *= part_denominator;

            const long long divisor = std::gcd(std::abs(numerator), denominator);
            numerator /= divisor;
            denominator /= divisor;

            if (position < expression.size()) {
                sign = expression[position] == '-' ? -1 : 1;
                ++position;
            }
        }

        if (numerator == 0) {
            return "0/1";
        }

        return std::to_string(numerator) + "/" + std::to_string(denominator);
    }
};
