#include <cstddef>
#include <string>

class Solution {
public:
    auto repeatedSubstringPattern(std::string text) -> bool {  // NOLINT(readability-convert-member-functions-to-static,performance-unnecessary-value-param): LeetCode template fixes the non-static member function with a by-value string parameter
        const std::size_t length = text.size();
        const std::size_t repeated_at = (text + text).find(text, 1);

        return repeated_at != length;
    }
};
