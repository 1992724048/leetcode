#include <cstddef>
#include <string>

namespace {

struct PalindromeRange {
    std::size_t start;
    std::size_t length;
};

auto expand_around_center(const std::string& text, const std::size_t center_left, const std::size_t center_right) -> PalindromeRange {
    if (text[center_left] != text[center_right]) {
        return PalindromeRange{.start = center_left, .length = 0};
    }

    std::size_t left = center_left;
    std::size_t right = center_right;
    while (left > 0 && right + 1 < text.size() && text[left - 1] == text[right + 1]) {
        --left;
        ++right;
    }

    return PalindromeRange{.start = left, .length = right - left + 1};
}

}  // namespace

class Solution {
public:
    auto longestPalindrome(std::string text) -> std::string {  // NOLINT(readability-convert-member-functions-to-static,performance-unnecessary-value-param): LeetCode template requires a non-static member function with a by-value parameter
        std::size_t best_start = 0;
        std::size_t best_length = 1;

        for (std::size_t center = 0; center < text.size(); ++center) {
            const PalindromeRange odd_range = expand_around_center(text, center, center);
            if (odd_range.length > best_length) {
                best_start = odd_range.start;
                best_length = odd_range.length;
            }

            if (center + 1 < text.size()) {
                const PalindromeRange even_range = expand_around_center(text, center, center + 1);
                if (even_range.length > best_length) {
                    best_start = even_range.start;
                    best_length = even_range.length;
                }
            }
        }

        return text.substr(best_start, best_length);
    }
};
