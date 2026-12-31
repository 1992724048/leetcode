#include <cstddef>
#include <string>
#include <vector>

namespace {

auto matches_single(char text_char, char pattern_char) -> bool {
    return pattern_char == '.' || pattern_char == text_char;
}

}  // namespace

class Solution {
public:
    auto isMatch(std::string text, std::string pattern) -> bool {  // NOLINT(readability-convert-member-functions-to-static,performance-unnecessary-value-param): LeetCode template requires a non-static member function with by-value parameters
        const std::size_t text_length = text.size();
        const std::size_t pattern_length = pattern.size();

        std::vector<std::vector<bool>> matched(text_length + 1, std::vector<bool>(pattern_length + 1, false));
        matched[0][0] = true;

        for (std::size_t pattern_index = 1; pattern_index <= pattern_length; ++pattern_index) {
            if (pattern_index >= 2 && pattern[pattern_index - 1] == '*') {
                matched[0][pattern_index] = matched[0][pattern_index - 2];
            }
        }

        for (std::size_t text_index = 1; text_index <= text_length; ++text_index) {
            for (std::size_t pattern_index = 1; pattern_index <= pattern_length; ++pattern_index) {
                const char pattern_char = pattern[pattern_index - 1];
                if (pattern_index >= 2 && pattern_char == '*') {
                    const char previous_char = pattern[pattern_index - 2];
                    const bool zero_occurrences = matched[text_index][pattern_index - 2];
                    const bool extra_occurrence = matches_single(text[text_index - 1], previous_char) && matched[text_index - 1][pattern_index];
                    matched[text_index][pattern_index] = zero_occurrences || extra_occurrence;
                } else {
                    const bool single_match = matches_single(text[text_index - 1], pattern_char) && matched[text_index - 1][pattern_index - 1];
                    matched[text_index][pattern_index] = single_match;
                }
            }
        }

        return matched[text_length][pattern_length];
    }
};
