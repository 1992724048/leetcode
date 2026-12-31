#include <cstddef>
#include <string>
#include <string_view>

namespace {

auto is_palindrome(const std::string_view text) -> bool {
    if (text.empty()) {
        return true;
    }

    std::size_t left = 0;
    std::size_t right = text.size() - 1;
    while (left < right) {
        if (text[left] != text[right]) {
            return false;
        }
        ++left;
        --right;
    }

    return true;
}

}  // namespace

class Solution {
public:
    auto validPalindrome(std::string input) -> bool {  // NOLINT(readability-convert-member-functions-to-static,performance-unnecessary-value-param): LeetCode template requires a non-static member function with a by-value parameter
        const std::string_view text = input;
        std::size_t left = 0;
        std::size_t right = text.size() - 1;
        while (left < right) {
            if (text[left] != text[right]) {
                return is_palindrome(text.substr(left + 1, right - left))
                    || is_palindrome(text.substr(left, right - left));
            }
            ++left;
            --right;
        }

        return true;
    }
};
