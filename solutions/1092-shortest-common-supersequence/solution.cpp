#include <algorithm>
#include <cstddef>
#include <string>
#include <vector>

class Solution {
public:
    auto shortestCommonSupersequence(std::string str1, std::string str2) -> std::string {  // NOLINT(readability-convert-member-functions-to-static,performance-unnecessary-value-param,bugprone-easily-swappable-parameters): LeetCode template requires a non-static member function with by-value parameters in this order
        const std::size_t rows = str1.size();
        const std::size_t cols = str2.size();
        std::vector<std::vector<int>> lcs(rows + 1, std::vector<int>(cols + 1, 0));
        for (std::size_t row = rows; row-- > 0;) {
            for (std::size_t col = cols; col-- > 0;) {
                if (str1[row] == str2[col]) {
                    lcs[row][col] = lcs[row + 1][col + 1] + 1;
                } else {
                    lcs[row][col] = std::max(lcs[row + 1][col], lcs[row][col + 1]);
                }
            }
        }

        std::string result;
        result.reserve(rows + cols);
        std::size_t row = 0;
        std::size_t col = 0;
        while (row < rows && col < cols) {
            if (str1[row] == str2[col]) {
                result.push_back(str1[row]);
                ++row;
                ++col;
            } else if (lcs[row + 1][col] >= lcs[row][col + 1]) {
                result.push_back(str1[row]);
                ++row;
            } else {
                result.push_back(str2[col]);
                ++col;
            }
        }
        result.append(str1, row, std::string::npos);
        result.append(str2, col, std::string::npos);
        return result;
    }
};
