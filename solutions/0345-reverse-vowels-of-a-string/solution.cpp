#include <cstddef>
#include <string>
#include <string_view>
#include <utility>

namespace {

constexpr std::string_view vowels = "aeiouAEIOU";

auto is_vowel(const char letter) -> bool {
    return vowels.find(letter) != std::string_view::npos;
}

}  // namespace

class Solution {
public:
    auto reverseVowels(std::string s) -> std::string {  // NOLINT(readability-convert-member-functions-to-static,performance-unnecessary-value-param,readability-identifier-length): LeetCode template fixes the non-static member signature and by-value parameter name
        std::size_t left = 0;
        std::size_t right = s.size();
        while (left < right) {
            while (left < right && !is_vowel(s[left])) {
                ++left;
            }

            while (left < right && !is_vowel(s[right - 1])) {
                --right;
            }

            if (left < right) {
                std::swap(s[left], s[right - 1]);
                ++left;
                --right;
            }
        }

        return s;
    }
};
