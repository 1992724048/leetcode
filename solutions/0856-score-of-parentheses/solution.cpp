#include <cstddef>
#include <string>
#include <vector>

class Solution {
public:
    auto scoreOfParentheses(std::string text) -> int {  // NOLINT(readability-convert-member-functions-to-static,performance-unnecessary-value-param): LeetCode template requires a non-static member function with a by-value parameter
        std::vector<int> pending;
        pending.reserve(text.size());
        pending.push_back(0);
        for (const char symbol : text) {
            if (symbol == '(') {
                pending.push_back(0);
            } else {
                const int inner = pending.back();
                pending.pop_back();
                const int value = (inner == 0) ? 1 : (2 * inner);
                pending.back() += value;
            }
        }

        return pending.back();
    }
};
