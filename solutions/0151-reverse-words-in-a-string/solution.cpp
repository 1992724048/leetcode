#include <cstddef>
#include <string>

class Solution {
public:
    auto reverseWords(std::string text) -> std::string {  // NOLINT(readability-convert-member-functions-to-static,performance-unnecessary-value-param): LeetCode template requires a non-static member function with a by-value parameter
        std::string reversed;
        std::size_t cursor = text.size();

        while (cursor > 0) {
            while (cursor > 0 && text[cursor - 1] == ' ') {
                --cursor;
            }

            if (cursor == 0) {
                break;
            }

            const std::size_t word_end = cursor;
            while (cursor > 0 && text[cursor - 1] != ' ') {
                --cursor;
            }

            if (!reversed.empty()) {
                reversed.push_back(' ');
            }

            reversed.append(text, cursor, word_end - cursor);
        }

        return reversed;
    }
};
