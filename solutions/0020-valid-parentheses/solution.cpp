#include <string>
#include <vector>

namespace {

auto matching_open_bracket(const char close_bracket) -> char {
    switch (close_bracket) {
        case ')':
            return '(';
        case ']':
            return '[';
        case '}':
            return '{';
        default:
            return '\0';
    }
}

}  // namespace

class Solution {
public:
    auto isValid(std::string text) -> bool {  // NOLINT(readability-convert-member-functions-to-static,performance-unnecessary-value-param): LeetCode template requires a non-static member function with a by-value parameter
        std::vector<char> open_brackets;

        for (const char bracket : text) {
            const char expected_open = matching_open_bracket(bracket);
            if (expected_open == '\0') {
                open_brackets.push_back(bracket);
                continue;
            }

            if (open_brackets.empty() || open_brackets.back() != expected_open) {
                return false;
            }

            open_brackets.pop_back();
        }

        return open_brackets.empty();
    }
};
