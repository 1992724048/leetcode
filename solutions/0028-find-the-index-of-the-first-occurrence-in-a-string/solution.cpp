#include <cstddef>
#include <string>
#include <vector>

class Solution {
public:
    auto strStr(std::string haystack, std::string needle) -> int {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        const std::size_t needle_length = needle.size();
        if (needle_length > haystack.size()) {
            return -1;
        }

        std::vector<std::size_t> failure(needle_length, 0);
        for (std::size_t index = 1, matched = 0; index < needle_length; ++index) {
            while (matched > 0 && needle[index] != needle[matched]) {
                matched = failure[matched - 1];
            }

            if (needle[index] == needle[matched]) {
                ++matched;
            }

            failure[index] = matched;
        }

        for (std::size_t index = 0, matched = 0; index < haystack.size(); ++index) {
            while (matched > 0 && haystack[index] != needle[matched]) {
                matched = failure[matched - 1];
            }

            if (haystack[index] == needle[matched]) {
                ++matched;
            }

            if (matched == needle_length) {
                return static_cast<int>(index + 1 - needle_length);
            }
        }

        return -1;
    }
};
