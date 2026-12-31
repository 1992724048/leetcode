#include <cstddef>
#include <numeric>
#include <vector>

class Solution {
public:
    auto combine(int n, int k) -> std::vector<std::vector<int>> {  // NOLINT(readability-convert-member-functions-to-static, readability-identifier-length, bugprone-easily-swappable-parameters): LeetCode template fixes the non-static member signature and parameter names
        const auto total = static_cast<std::size_t>(n);
        const auto selection = static_cast<std::size_t>(k);

        std::vector<std::vector<int>> results;
        std::vector<int> current(selection);
        std::iota(current.begin(), current.end(), 1);

        while (true) {
            results.push_back(current);

            std::size_t pivot = selection;
            while (pivot > 0 && static_cast<std::size_t>(current[pivot - 1]) == total - selection + pivot) {
                --pivot;
            }

            if (pivot == 0) {
                break;
            }

            const std::size_t pivot_index = pivot - 1;
            ++current[pivot_index];
            for (std::size_t index = pivot_index + 1; index < selection; ++index) {
                current[index] = current[index - 1] + 1;
            }
        }

        return results;
    }
};
