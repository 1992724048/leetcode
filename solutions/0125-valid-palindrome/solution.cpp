#include <cstddef>
#include <string>

namespace {

auto is_alphanumeric(char character) -> bool {
    const bool is_digit = character >= '0' && character <= '9';
    const bool is_lower = character >= 'a' && character <= 'z';
    const bool is_upper = character >= 'A' && character <= 'Z';

    return is_digit || is_lower || is_upper;
}

auto to_lower(char character) -> char {
    if (character >= 'A' && character <= 'Z') {
        return static_cast<char>(character - 'A' + 'a');
    }

    return character;
}

}  // namespace

class Solution {
public:
    auto isPalindrome(std::string text) -> bool {  // NOLINT(readability-convert-member-functions-to-static,performance-unnecessary-value-param): LeetCode template requires a non-static member function with a by-value parameter
        std::size_t left = 0;
        std::size_t right = text.size();

        while (left < right) {
            if (!is_alphanumeric(text.at(left))) {
                ++left;
                continue;
            }

            if (!is_alphanumeric(text.at(right - 1))) {
                --right;
                continue;
            }

            if (to_lower(text.at(left)) != to_lower(text.at(right - 1))) {
                return false;
            }

            ++left;
            --right;
        }

        return true;
    }
};
