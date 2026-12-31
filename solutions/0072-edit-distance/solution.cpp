#include <algorithm>
#include <cstddef>
#include <string>
#include <utility>
#include <vector>

class Solution {
public:
    auto minDistance(std::string word1, std::string word2) -> int {  // NOLINT(readability-convert-member-functions-to-static, performance-unnecessary-value-param, bugprone-easily-swappable-parameters): LeetCode template requires a non-static member function with fixed by-value parameters
        const std::size_t source_length = word1.size();
        const std::size_t target_length = word2.size();

        std::vector<std::size_t> previous_row(target_length + 1);
        std::vector<std::size_t> current_row(target_length + 1);
        for (std::size_t column = 0; column <= target_length; ++column) {
            previous_row[column] = column;
        }

        for (std::size_t row = 1; row <= source_length; ++row) {
            current_row[0] = row;

            for (std::size_t column = 1; column <= target_length; ++column) {
                if (word1[row - 1] == word2[column - 1]) {
                    current_row[column] = previous_row[column - 1];
                    continue;
                }

                const std::size_t replace_cost = previous_row[column - 1];
                const std::size_t delete_cost = previous_row[column];
                const std::size_t insert_cost = current_row[column - 1];
                current_row[column] = 1 + std::min({replace_cost, delete_cost, insert_cost});
            }

            std::swap(previous_row, current_row);
        }

        return static_cast<int>(previous_row[target_length]);
    }
};
