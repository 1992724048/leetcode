#include <cstddef>
#include <string>
#include <utility>

class Solution {
public:
    auto reverseOnlyLetters(std::string text) -> std::string {  // NOLINT(readability-convert-member-functions-to-static,performance-unnecessary-value-param): LeetCode template requires a non-static member function with a by-value parameter
        std::size_t left = 0;
        std::size_t right = text.size() - 1;

        while (left < right) {
            if (!is_ascii_letter(text[left])) {
                ++left;
            } else if (!is_ascii_letter(text[right])) {
                --right;
            } else {
                std::swap(text[left], text[right]);
                ++left;
                --right;
            }
        }

        return text;
    }

private:
    static auto is_ascii_letter(char character) -> bool {
        const auto code = static_cast<unsigned char>(character);
        return (code >= 'a' && code <= 'z') || (code >= 'A' && code <= 'Z');
    }
};
