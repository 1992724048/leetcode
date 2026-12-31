#include <cstddef>
#include <cstdint>
#include <numeric>
#include <string>
#include <vector>

namespace {

auto apply_operator(std::vector<std::int64_t>& terms, const std::int64_t number, const char operation) -> void {  // NOLINT(bugprone-easily-swappable-parameters): an operand value and its pending operator are distinct roles
    if (operation == '+') {
        terms.push_back(number);
    } else if (operation == '-') {
        terms.push_back(-number);
    } else if (operation == '*') {
        terms.back() *= number;
    } else if (operation == '/' && number != 0) {
        terms.back() /= number;
    }
}

}  // namespace

class Solution {
public:
    auto calculate(std::string s) -> int {  // NOLINT(readability-convert-member-functions-to-static, performance-unnecessary-value-param, readability-identifier-length): LeetCode template fixes the non-static member signature, by-value parameter, and parameter name
        constexpr std::int64_t base = 10;
        std::vector<std::int64_t> terms;
        std::int64_t number = 0;
        char operation = '+';

        for (std::size_t index = 0; index <= s.size(); ++index) {
            const char symbol = index < s.size() ? s[index] : '+';
            if (symbol == ' ') {
                continue;
            }

            if (symbol >= '0' && symbol <= '9') {
                number = (number * base) + (symbol - '0');
                continue;
            }

            apply_operator(terms, number, operation);
            number = 0;
            operation = symbol;
        }

        return static_cast<int>(std::accumulate(terms.begin(), terms.end(), std::int64_t{0}));
    }
};
