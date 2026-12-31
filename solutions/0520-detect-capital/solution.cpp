#include <cctype>
#include <string>

class Solution {
public:
    auto detectCapitalUse(std::string word) -> bool {  // NOLINT(readability-convert-member-functions-to-static,performance-unnecessary-value-param): LeetCode template requires a non-static member function with a by-value string parameter
        int capital_count = 0;
        for (const char letter : word) {
            if (std::isupper(static_cast<unsigned char>(letter)) != 0) {
                ++capital_count;
            }
        }

        const int length = static_cast<int>(word.size());
        const bool first_capital = std::isupper(static_cast<unsigned char>(word.front())) != 0;
        return capital_count == length || capital_count == 0 || (capital_count == 1 && first_capital);
    }
};
