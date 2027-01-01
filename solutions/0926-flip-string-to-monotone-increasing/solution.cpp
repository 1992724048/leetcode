#include <algorithm>
#include <string>

class Solution {
public:
    auto minFlipsMonoIncr(std::string text) -> int {  // NOLINT(readability-convert-member-functions-to-static,performance-unnecessary-value-param): LeetCode template requires a non-static member function with a by-value parameter
        int ones = 0;
        int flips = 0;

        for (const char symbol : text) {
            if (symbol == '1') {
                ++ones;
            } else {
                ++flips;
            }

            flips = std::min(flips, ones);
        }

        return flips;
    }
};
