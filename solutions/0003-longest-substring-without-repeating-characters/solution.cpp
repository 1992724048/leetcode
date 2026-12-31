#include <algorithm>
#include <array>
#include <cstddef>
#include <string>

class Solution {
public:
    auto lengthOfLongestSubstring(std::string text) -> int {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        constexpr std::size_t symbol_table_size = 256;
        std::array<int, symbol_table_size> last_seen{};
        last_seen.fill(-1);

        int left = 0;
        int longest = 0;
        const int length = static_cast<int>(text.size());

        for (int right = 0; right < length; ++right) {
            const auto symbol = static_cast<unsigned char>(text[static_cast<std::size_t>(right)]);
            if (last_seen.at(symbol) >= left) {
                left = last_seen.at(symbol) + 1;
            }

            last_seen.at(symbol) = right;
            longest = std::max(longest, right - left + 1);
        }

        return longest;
    }
};
