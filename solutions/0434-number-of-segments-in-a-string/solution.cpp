#include <string>

class Solution {
public:
    auto countSegments(std::string text) -> int {  // NOLINT(readability-convert-member-functions-to-static,performance-unnecessary-value-param): LeetCode template requires a non-static member function with a by-value string parameter
        int segments = 0;
        bool inside_segment = false;

        for (const char symbol : text) {
            if (symbol == ' ') {
                inside_segment = false;
                continue;
            }

            if (!inside_segment) {
                ++segments;
                inside_segment = true;
            }
        }

        return segments;
    }
};
