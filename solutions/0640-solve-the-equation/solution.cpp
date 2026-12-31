#include <cctype>
#include <cstddef>
#include <string>
#include <string_view>
#include <utility>

namespace {
constexpr long long decimal_base = 10;

auto parse_side(std::string_view expression) -> std::pair<long long, long long> {
    long long coefficient = 0;
    long long constant = 0;
    std::size_t index = 0;
    int sign = 1;

    while (index < expression.size()) {
        const char current = expression[index];
        if (current == '+') {
            sign = 1;
            ++index;
            continue;
        }
        if (current == '-') {
            sign = -1;
            ++index;
            continue;
        }
        if (current == 'x') {
            coefficient += sign;
            sign = 1;
            ++index;
            continue;
        }

        long long value = 0;
        while (index < expression.size() && std::isdigit(static_cast<unsigned char>(expression[index])) != 0) {
            value = (value * decimal_base) + (expression[index] - '0');
            ++index;
        }
        if (index < expression.size() && expression[index] == 'x') {
            coefficient += sign * value;
            ++index;
        } else {
            constant += sign * value;
        }
        sign = 1;
    }

    return {coefficient, constant};
}
}  // namespace

class Solution {
public:
    auto solveEquation(std::string equation) -> std::string {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        const std::size_t equals_pos = equation.find('=');
        const std::string_view left(equation.data(), equals_pos);
        const std::string_view right(equation.data() + equals_pos + 1, equation.size() - equals_pos - 1);

        const auto [left_coefficient, left_constant] = parse_side(left);
        const auto [right_coefficient, right_constant] = parse_side(right);

        const long long coefficient = left_coefficient - right_coefficient;
        const long long constant = right_constant - left_constant;
        if (coefficient == 0) {
            return constant == 0 ? "Infinite solutions" : "No solution";
        }

        return "x=" + std::to_string(constant / coefficient);
    }
};
