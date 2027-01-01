#include <algorithm>
#include <cstddef>
#include <string>
#include <unordered_map>
#include <vector>

class Solution {
public:
    auto maxEqualRowsAfterFlips(std::vector<std::vector<int>>& matrix) -> int {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        std::unordered_map<std::string, int> pattern_counts;
        pattern_counts.reserve(matrix.size() * 2);
        int best_count = 0;
        for (const std::vector<int>& row : matrix) {
            std::string pattern;
            pattern.reserve(row.size());
            for (const int value : row) {
                pattern.push_back(value == row[0] ? '1' : '0');
            }

            const int count = ++pattern_counts[pattern];
            best_count = std::max(best_count, count);
        }

        return best_count;
    }
};
