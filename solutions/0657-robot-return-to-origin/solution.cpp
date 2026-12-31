#include <string>

class Solution {
public:
    auto judgeCircle(std::string moves) -> bool {  // NOLINT(performance-unnecessary-value-param, readability-convert-member-functions-to-static): LeetCode template fixes the by-value parameter and non-static member function
        int horizontal = 0;
        int vertical = 0;
        for (const char move : moves) {
            if (move == 'R') {
                ++horizontal;
            } else if (move == 'L') {
                --horizontal;
            } else if (move == 'U') {
                ++vertical;
            } else if (move == 'D') {
                --vertical;
            }
        }

        return horizontal == 0 && vertical == 0;
    }
};
