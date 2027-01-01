#include <string>

class Solution {
public:
    auto removeOuterParentheses(std::string brackets) -> std::string {  // NOLINT(readability-convert-member-functions-to-static,performance-unnecessary-value-param): LeetCode template requires a non-static member function with by-value parameters
        std::string result;
        result.reserve(brackets.size());
        int depth = 0;
        for (const char bracket : brackets) {
            if (bracket == '(') {
                if (depth > 0) {
                    result.push_back(bracket);
                }

                ++depth;
                continue;
            }

            --depth;
            if (depth > 0) {
                result.push_back(bracket);
            }
        }

        return result;
    }
};
