#include <algorithm>
#include <cstddef>
#include <string>
#include <vector>

class Solution {
public:
    auto minimumDeleteSum(std::string s1, std::string s2) -> int {  // NOLINT(readability-convert-member-functions-to-static,performance-unnecessary-value-param,bugprone-easily-swappable-parameters,readability-identifier-length): LeetCode template fixes the non-static member signature, by-value parameters and parameter names s1/s2
        std::vector<int> costs(s2.size() + 1, 0);
        for (std::size_t index = 1; index <= s2.size(); ++index) {
            costs[index] = costs[index - 1] + static_cast<unsigned char>(s2[index - 1]);
        }

        for (std::size_t row = 1; row <= s1.size(); ++row) {
            const int first_cost = static_cast<unsigned char>(s1[row - 1]);
            int diagonal = costs[0];
            costs[0] += first_cost;

            for (std::size_t column = 1; column <= s2.size(); ++column) {
                const int second_cost = static_cast<unsigned char>(s2[column - 1]);
                const int previous_row = costs[column];
                if (s1[row - 1] == s2[column - 1]) {
                    costs[column] = diagonal;
                } else {
                    costs[column] = std::min(costs[column] + first_cost, costs[column - 1] + second_cost);
                }
                diagonal = previous_row;
            }
        }

        return costs[s2.size()];
    }
};
