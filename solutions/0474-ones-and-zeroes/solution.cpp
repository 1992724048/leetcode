#include <algorithm>
#include <cstddef>
#include <string>
#include <vector>

class Solution {
public:
    auto findMaxForm(std::vector<std::string>& strs, int max_zeros, int max_ones) -> int {  // NOLINT(readability-convert-member-functions-to-static,bugprone-easily-swappable-parameters): LeetCode template requires a non-static member function with the (m, n) budget order
        std::vector<std::vector<int>> best(
            static_cast<std::size_t>(max_zeros + 1),
            std::vector<int>(static_cast<std::size_t>(max_ones + 1), 0));

        for (const std::string& text : strs) {
            const int zeros = static_cast<int>(std::count(text.begin(), text.end(), '0'));
            const int ones = static_cast<int>(text.size()) - zeros;

            for (int zero_budget = max_zeros; zero_budget >= zeros; --zero_budget) {
                for (int one_budget = max_ones; one_budget >= ones; --one_budget) {
                    best[zero_budget][one_budget] = std::max(
                        best[zero_budget][one_budget],
                        best[zero_budget - zeros][one_budget - ones] + 1);
                }
            }
        }

        return best[max_zeros][max_ones];
    }
};
