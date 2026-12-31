#include <algorithm>
#include <cstddef>
#include <string>
#include <vector>

class Solution {
public:
    auto minDistance(std::string first_word, std::string second_word) -> int {  // NOLINT(readability-convert-member-functions-to-static,performance-unnecessary-value-param,bugprone-easily-swappable-parameters): LeetCode template requires a non-static member function and by-value string parameters
        const std::size_t rows = first_word.size() + 1;
        const std::size_t cols = second_word.size() + 1;
        std::vector<std::size_t> previous(cols, 0);
        std::vector<std::size_t> current(cols, 0);

        for (std::size_t row = 1; row < rows; ++row) {
            for (std::size_t col = 1; col < cols; ++col) {
                if (first_word.at(row - 1) == second_word.at(col - 1)) {
                    current.at(col) = previous.at(col - 1) + 1;
                } else {
                    current.at(col) = std::max(previous.at(col), current.at(col - 1));
                }
            }
            previous.swap(current);
        }

        const std::size_t total_length = first_word.size() + second_word.size();
        const std::size_t lcs_length = previous.at(cols - 1);

        return static_cast<int>(total_length - (2 * lcs_length));
    }
};
