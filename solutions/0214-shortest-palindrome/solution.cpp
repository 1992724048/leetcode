#include <algorithm>
#include <cstddef>
#include <string>
#include <vector>

class Solution {
public:
    auto shortestPalindrome(std::string text) -> std::string {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        const std::string reversed(text.rbegin(), text.rend());
        const std::string combined = text + '#' + reversed;
        std::vector<std::size_t> prefix(combined.size(), 0);
        for (std::size_t index = 1; index < combined.size(); ++index) {
            std::size_t border = prefix[index - 1];
            while (border > 0 && combined[index] != combined[border]) {
                border = prefix[border - 1];
            }

            if (combined[index] == combined[border]) {
                ++border;
            }

            prefix[index] = border;
        }

        const std::size_t palindromic_prefix_length = prefix.back();
        std::string result = text.substr(palindromic_prefix_length);
        std::ranges::reverse(result);
        result += text;
        return result;
    }
};
