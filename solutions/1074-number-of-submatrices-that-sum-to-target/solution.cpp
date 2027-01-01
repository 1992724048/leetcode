#include <algorithm>
#include <cstddef>
#include <unordered_map>
#include <vector>

class Solution {
public:
    auto numSubmatrixSumTarget(std::vector<std::vector<int>>& matrix, int target) -> int {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        const std::size_t row_count = matrix.size();
        const std::size_t col_count = matrix[0].size();

        int total = 0;
        std::vector<int> column_sums(col_count, 0);
        for (std::size_t top = 0; top < row_count; ++top) {
            std::ranges::fill(column_sums, 0);
            for (std::size_t bottom = top; bottom < row_count; ++bottom) {
                for (std::size_t col = 0; col < col_count; ++col) {
                    column_sums[col] += matrix[bottom][col];
                }

                total += count_target_subarrays(column_sums, target);
            }
        }

        return total;
    }

private:
    static auto count_target_subarrays(const std::vector<int>& values, int target) -> int {
        std::unordered_map<int, int> prefix_counts;
        prefix_counts.reserve((values.size() * 2) + 1);
        prefix_counts[0] = 1;

        int matches = 0;
        int prefix = 0;
        for (const int value : values) {
            prefix += value;
            const auto found = prefix_counts.find(prefix - target);
            if (found != prefix_counts.end()) {
                matches += found->second;
            }
            ++prefix_counts[prefix];
        }

        return matches;
    }
};
