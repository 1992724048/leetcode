#include <algorithm>
#include <cstddef>
#include <string>

class Solution {
public:
    auto reverseWords(std::string s) -> std::string {  // NOLINT(readability-convert-member-functions-to-static,readability-identifier-length): LeetCode template requires a non-static member function and parameter name s
        std::size_t word_begin = 0;

        while (word_begin < s.size()) {
            std::size_t word_end = word_begin;
            while (word_end < s.size() && s.at(word_end) != ' ') {
                ++word_end;
            }

            std::reverse(s.begin() + static_cast<std::ptrdiff_t>(word_begin), s.begin() + static_cast<std::ptrdiff_t>(word_end));
            word_begin = word_end + 1;
        }

        return s;
    }
};
