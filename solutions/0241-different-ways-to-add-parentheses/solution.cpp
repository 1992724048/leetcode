#include <cstddef>
#include <string>
#include <vector>

namespace {

constexpr int decimal_base = 10;

auto parse_number(const std::string& expression, std::size_t begin, std::size_t end) -> int {
    int value = 0;
    for (std::size_t index = begin; index < end; ++index) {
        value = (value * decimal_base) + (expression[index] - '0');
    }

    return value;
}

auto compute_all(const std::string& expression, std::size_t begin, std::size_t end) -> std::vector<int> {
    std::vector<int> results;
    bool has_operator = false;

    for (std::size_t index = begin; index < end; ++index) {
        const char symbol = expression[index];
        if (symbol != '+' && symbol != '-' && symbol != '*') {
            continue;
        }

        has_operator = true;

        const std::vector<int> left_values = compute_all(expression, begin, index);
        const std::vector<int> right_values = compute_all(expression, index + 1, end);

        for (const int left : left_values) {
            for (const int right : right_values) {
                if (symbol == '+') {
                    results.push_back(left + right);
                } else if (symbol == '-') {
                    results.push_back(left - right);
                } else {
                    results.push_back(left * right);
                }
            }
        }
    }

    if (!has_operator) {
        results.push_back(parse_number(expression, begin, end));
    }

    return results;
}

}  // namespace

class Solution {
public:
    auto diffWaysToCompute(std::string expression) -> std::vector<int> {  // NOLINT(readability-convert-member-functions-to-static, performance-unnecessary-value-param): LeetCode template fixes the non-static member signature by value
        return compute_all(expression, 0, expression.size());
    }
};
