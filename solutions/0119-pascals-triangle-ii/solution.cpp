#include <cstddef>
#include <vector>

class Solution {
public:
    auto getRow(int rowIndex) -> std::vector<int> {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        const auto target_row = static_cast<std::size_t>(rowIndex);
        std::vector<int> row_values(target_row + 1, 1);

        for (std::size_t level = 2; level <= target_row; ++level) {
            for (std::size_t pos = level - 1; pos > 0; --pos) {
                row_values[pos] += row_values[pos - 1];
            }
        }

        return row_values;
    }
};
