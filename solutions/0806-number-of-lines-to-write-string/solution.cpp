#include <cstddef>
#include <string>
#include <vector>

class Solution {
public:
    auto numberOfLines(std::vector<int>& widths, std::string s) -> std::vector<int> {  // NOLINT(readability-convert-member-functions-to-static, performance-unnecessary-value-param, readability-identifier-length): LeetCode template requires a non-static member function with a by-value parameter and fixes the parameter name
        constexpr int line_capacity = 100;
        int line_count = 1;
        int current_width = 0;

        for (const char letter : s) {
            const auto letter_index = static_cast<std::size_t>(letter - 'a');
            const int letter_width = widths[letter_index];
            if (current_width + letter_width > line_capacity) {
                ++line_count;
                current_width = 0;
            }
            current_width += letter_width;
        }

        return {line_count, current_width};
    }
};
