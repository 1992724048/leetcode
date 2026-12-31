#include <algorithm>
#include <cstddef>
#include <string>
#include <string_view>

class Solution {
public:
    auto countBinarySubstrings(std::string source) -> int {  // NOLINT(readability-convert-member-functions-to-static,performance-unnecessary-value-param): LeetCode template requires a non-static member function with a by-value parameter
        const std::string_view text = source;
        int total = 0;
        int previous_run = 0;
        std::size_t index = 0;
        while (index < text.size()) {
            const char current = text[index];
            std::size_t end = index;
            while (end < text.size() && text[end] == current) {
                ++end;
            }

            const int current_run = static_cast<int>(end - index);
            total += std::min(previous_run, current_run);
            previous_run = current_run;
            index = end;
        }

        return total;
    }
};
