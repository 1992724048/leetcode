#include <algorithm>
#include <cstddef>
#include <string>
#include <vector>

class Solution {
public:
    auto longestCommonSubsequence(std::string text1, std::string text2) -> int {  // NOLINT(readability-convert-member-functions-to-static,performance-unnecessary-value-param): LeetCode template requires a non-static member function with by-value parameters
        const std::size_t column_count = text2.size();
        std::vector<int> previous(column_count + 1, 0);
        std::vector<int> current(column_count + 1, 0);

        for (std::size_t row = 1; row <= text1.size(); ++row) {
            for (std::size_t column = 1; column <= column_count; ++column) {
                if (text1[row - 1] == text2[column - 1]) {
                    current[column] = previous[column - 1] + 1;
                } else {
                    current[column] = std::max(previous[column], current[column - 1]);
                }
            }
            std::swap(previous, current);
        }

        return previous[column_count];
    }
};
