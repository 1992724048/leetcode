#include <cstddef>
#include <string>
#include <string_view>

namespace {

auto evaluate_expression(std::string_view expression, std::size_t& pos) -> bool {
    const char token = expression[pos];
    ++pos;
    if (token == 't') {
        return true;
    }
    if (token == 'f') {
        return false;
    }

    ++pos;
    bool result = (token == '&');
    while (expression[pos] != ')') {
        const bool operand = evaluate_expression(expression, pos);
        if (token == '&') {
            result = result && operand;
        } else if (token == '|') {
            result = result || operand;
        } else {
            result = !operand;
        }
        if (expression[pos] == ',') {
            ++pos;
        }
    }
    ++pos;
    return result;
}

}  // namespace

class Solution {
public:
    auto parseBoolExpr(std::string expression) -> bool {  // NOLINT(readability-convert-member-functions-to-static,performance-unnecessary-value-param): LeetCode template requires a non-static member function with a by-value parameter
        std::size_t pos = 0;
        return evaluate_expression(expression, pos);
    }
};
