#include <algorithm>
#include <cstddef>
#include <string>
#include <vector>

class Solution {
public:
    auto longestPalindromeSubseq(std::string text) -> int {  // NOLINT(readability-convert-member-functions-to-static,performance-unnecessary-value-param): LeetCode template requires a non-static member function with a by-value string parameter
        const std::size_t length = text.size();
        std::vector<int> best(length, 0);

        for (std::size_t i = length; i-- > 0;) {
            int diagonal = 0;
            best[i] = 1;
            for (std::size_t j = i + 1; j < length; ++j) {
                const int next_diagonal = best[j];
                if (text[i] == text[j]) {
                    best[j] = diagonal + 2;
                } else {
                    best[j] = std::max(best[j], best[j - 1]);
                }
                diagonal = next_diagonal;
            }
        }

        return best.back();
    }
};
