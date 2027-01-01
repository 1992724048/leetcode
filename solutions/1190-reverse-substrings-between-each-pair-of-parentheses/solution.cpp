#include <algorithm>
#include <string>
#include <utility>
#include <vector>

class Solution {
public:
    auto reverseParentheses(std::string s) -> std::string {  // NOLINT(readability-convert-member-functions-to-static,performance-unnecessary-value-param,readability-identifier-length): LeetCode template fixes the non-static member signature, by-value parameter and parameter name
        std::vector<std::string> saved_prefixes;
        std::string current;

        for (const char token : s) {
            if (token == '(') {
                saved_prefixes.push_back(std::move(current));
                current.clear();
            } else if (token == ')') {
                std::ranges::reverse(current);
                std::string prefix = std::move(saved_prefixes.back());
                saved_prefixes.pop_back();
                prefix += current;
                current = std::move(prefix);
            } else {
                current.push_back(token);
            }
        }

        return current;
    }
};
