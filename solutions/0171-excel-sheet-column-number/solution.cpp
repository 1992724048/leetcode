#include <string>

class Solution {
public:
    auto titleToNumber(std::string columnTitle) -> int {  // NOLINT(performance-unnecessary-value-param, readability-convert-member-functions-to-static): LeetCode template fixes the signature
        constexpr int alphabet_size = 26;
        int result = 0;

        for (const char letter : columnTitle) {
            const int digit = (letter - 'A') + 1;
            result = (result * alphabet_size) + digit;
        }

        return result;
    }
};
