#include <cstddef>
#include <string>
#include <string_view>

class Solution {
public:
    auto longestDecomposition(std::string text) -> int {  // NOLINT(readability-convert-member-functions-to-static,performance-unnecessary-value-param): LeetCode template requires a non-static member function with a by-value parameter
        return count_chunks(std::string_view(text));
    }

private:
    static auto count_chunks(std::string_view remaining) -> int {
        const std::size_t length = remaining.size();
        if (length == 0) {
            return 0;
        }

        // Taking the shortest matching outer pair keeps the most room for inner chunks.
        for (std::size_t part = 1; part * 2 <= length; ++part) {
            if (remaining.substr(0, part) == remaining.substr(length - part, part)) {
                return 2 + count_chunks(remaining.substr(part, length - (part * 2)));
            }
        }

        return 1;
    }
};
