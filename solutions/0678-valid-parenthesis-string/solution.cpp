#include <algorithm>
#include <string>

class Solution {
public:
    auto checkValidString(const std::string& s) -> bool {  // NOLINT(readability-convert-member-functions-to-static, readability-identifier-length): LeetCode template fixes the non-static signature and parameter name
        int low = 0;
        int high = 0;
        for (const char symbol : s) {
            if (symbol == '(') {
                ++low;
                ++high;
            } else if (symbol == ')') {
                low = std::max(0, low - 1);
                --high;
            } else {
                low = std::max(0, low - 1);
                ++high;
            }

            if (high < 0) {
                return false;
            }
        }

        return low == 0;
    }
};
