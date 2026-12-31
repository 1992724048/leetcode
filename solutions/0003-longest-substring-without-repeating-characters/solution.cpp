#include <algorithm>
#include <array>
#include <cstddef>
#include <string>

class Solution {
public:
    int lengthOfLongestSubstring(std::string text) {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        std::array<int, 256> last_seen;
        last_seen.fill(-1);

        int left = 0;
        int longest = 0;
        const int length = static_cast<int>(text.size());

        for (int right = 0; right < length; ++right) {
            const auto symbol = static_cast<unsigned char>(text[static_cast<std::size_t>(right)]);
            if (last_seen[symbol] >= left) {
                left = last_seen[symbol] + 1;
            }

            last_seen[symbol] = right;
            longest = std::max(longest, right - left + 1);
        }

        return longest;
    }
};
