#include <string>

class Solution {
public:
    auto minAddToMakeValid(std::string text) -> int {  // NOLINT(readability-convert-member-functions-to-static,performance-unnecessary-value-param): LeetCode template requires a non-static member function with a by-value parameter
        int balance = 0;
        int additions = 0;

        for (const char bracket : text) {
            if (bracket == '(') {
                ++balance;
            } else if (balance > 0) {
                --balance;
            } else {
                ++additions;
            }
        }

        return additions + balance;
    }
};
