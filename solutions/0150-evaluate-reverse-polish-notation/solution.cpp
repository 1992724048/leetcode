#include <cstdint>
#include <string>
#include <vector>

namespace {

auto is_operator(const std::string& token) -> bool {
    if (token.size() != 1) {
        return false;
    }

    const char symbol = token.front();
    return symbol == '+' || symbol == '-' || symbol == '*' || symbol == '/';
}

}  // namespace

class Solution {
public:
    auto evalRPN(std::vector<std::string>& tokens) -> int {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        std::vector<std::int64_t> operands;

        for (const std::string& token : tokens) {
            if (!is_operator(token)) {
                operands.push_back(std::stoll(token));
                continue;
            }

            const std::int64_t right = operands.back();
            operands.pop_back();
            const std::int64_t left = operands.back();
            operands.pop_back();

            std::int64_t result = 0;
            const char symbol = token.front();
            if (symbol == '+') {
                result = left + right;
            } else if (symbol == '-') {
                result = left - right;
            } else if (symbol == '*') {
                result = left * right;
            } else {
                result = left / right;
            }

            operands.push_back(result);
        }

        return static_cast<int>(operands.back());
    }
};
