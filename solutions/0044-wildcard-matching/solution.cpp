#include <cstddef>
#include <string>

class Solution {
public:
    auto isMatch(std::string text, std::string pattern) -> bool {  // NOLINT(readability-convert-member-functions-to-static,performance-unnecessary-value-param): LeetCode template requires a non-static member function with by-value parameters
        const std::size_t text_length = text.size();
        const std::size_t pattern_length = pattern.size();
        std::size_t text_index = 0;
        std::size_t pattern_index = 0;
        std::size_t star_index = std::string::npos;
        std::size_t star_match_start = 0;

        while (text_index < text_length) {
            const bool pattern_available = pattern_index < pattern_length;
            if (pattern_available && (pattern.at(pattern_index) == '?' || pattern.at(pattern_index) == text.at(text_index))) {
                ++text_index;
                ++pattern_index;
            } else if (pattern_available && pattern.at(pattern_index) == '*') {
                star_index = pattern_index;
                star_match_start = text_index;
                ++pattern_index;
            } else if (star_index != std::string::npos) {
                ++star_match_start;
                text_index = star_match_start;
                pattern_index = star_index + 1;
            } else {
                return false;
            }
        }

        while (pattern_index < pattern_length && pattern.at(pattern_index) == '*') {
            ++pattern_index;
        }

        return pattern_index == pattern_length;
    }
};
