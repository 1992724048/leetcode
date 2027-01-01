#include <algorithm>
#include <cstddef>
#include <utility>
#include <vector>

class Solution {
public:
    auto champagneTower(int poured, int query_row, int query_glass) -> double {  // NOLINT(readability-convert-member-functions-to-static,bugprone-easily-swappable-parameters): LeetCode template fixes the non-static member signature and parameter list
        constexpr double glass_capacity = 1.0;
        constexpr double split_divisor = 2.0;

        std::vector<double> row{static_cast<double>(poured)};
        for (int row_index = 0; row_index < query_row; ++row_index) {
            std::vector<double> next(row.size() + 1, 0.0);
            for (std::size_t glass = 0; glass < row.size(); ++glass) {
                const double overflow = (row[glass] - glass_capacity) / split_divisor;
                if (overflow > 0.0) {
                    next[glass] += overflow;
                    next[glass + 1] += overflow;
                }
            }
            row = std::move(next);
        }

        return std::clamp(row[static_cast<std::size_t>(query_glass)], 0.0, glass_capacity);
    }
};
