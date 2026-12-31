#include <cstddef>
#include <string>
#include <vector>

class Solution {
public:
    auto longestPalindrome(std::string text) -> int {  // NOLINT(readability-convert-member-functions-to-static,performance-unnecessary-value-param): LeetCode template fixes the non-static member signature and by-value parameter
        constexpr std::size_t ascii_size = 128;
        std::vector<int> counts(ascii_size, 0);
        for (const char letter : text) {
            ++counts[static_cast<unsigned char>(letter)];
        }

        int paired_length = 0;
        bool has_odd_count = false;
        for (const int count : counts) {
            paired_length += count / 2 * 2;
            has_odd_count = has_odd_count || count % 2 != 0;
        }

        return has_odd_count ? paired_length + 1 : paired_length;
    }
};
