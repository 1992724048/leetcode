#include <algorithm>
#include <cstddef>
#include <string>
#include <vector>

class Solution {
public:
    auto minCut(std::string text) -> int {  // NOLINT(readability-convert-member-functions-to-static,performance-unnecessary-value-param): LeetCode template requires a non-static member function with a by-value string parameter
        const std::size_t length = text.size();
        std::vector<std::vector<bool>> palindrome(length, std::vector<bool>(length, false));
        std::vector<int> min_cuts(length + 1, static_cast<int>(length));
        min_cuts[0] = -1;

        for (std::size_t end = 0; end < length; ++end) {
            for (std::size_t start = end + 1; start-- > 0;) {
                if (text[start] != text[end] || (end - start > 1 && !palindrome[start + 1][end - 1])) {
                    continue;
                }

                palindrome[start][end] = true;
                min_cuts[end + 1] = std::min(min_cuts[end + 1], min_cuts[start] + 1);
            }
        }

        return min_cuts[length];
    }
};
