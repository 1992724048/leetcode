#include <cstddef>
#include <string>

class Solution {
public:
    auto lengthOfLastWord(std::string text) -> int {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        std::size_t index = text.size();
        while (index > 0 && text.at(index - 1) == ' ') {
            --index;
        }

        const std::size_t word_end = index;
        while (index > 0 && text.at(index - 1) != ' ') {
            --index;
        }

        return static_cast<int>(word_end - index);
    }
};
