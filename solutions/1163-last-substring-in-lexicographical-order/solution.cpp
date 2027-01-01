#include <algorithm>
#include <cstddef>
#include <string>

class Solution {
public:
    auto lastSubstring(std::string s) -> std::string {  // NOLINT(readability-convert-member-functions-to-static,performance-unnecessary-value-param,readability-identifier-length): LeetCode template fixes the non-static member signature and parameter name
        const std::size_t length = s.size();
        std::size_t best_start = 0;
        std::size_t challenger = 1;
        std::size_t offset = 0;

        while (challenger + offset < length) {
            const char best_char = s[best_start + offset];
            const char challenger_char = s[challenger + offset];
            if (best_char == challenger_char) {
                ++offset;
            } else if (best_char < challenger_char) {
                best_start = std::max(best_start + offset + 1, challenger);
                challenger = best_start + 1;
                offset = 0;
            } else {
                challenger = challenger + offset + 1;
                offset = 0;
            }
        }

        return s.substr(best_start);
    }
};
