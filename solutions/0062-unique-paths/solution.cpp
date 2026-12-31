#include <cstddef>
#include <vector>

class Solution {
public:
    auto uniquePaths(int row_count, int column_count) -> int {  // NOLINT(readability-convert-member-functions-to-static, bugprone-easily-swappable-parameters): LeetCode template requires a non-static member function with a fixed parameter order
        const auto column_size = static_cast<std::size_t>(column_count);
        std::vector<int> paths(column_size, 1);

        for (int row = 1; row < row_count; ++row) {
            for (std::size_t column = 1; column < column_size; ++column) {
                paths.at(column) += paths.at(column - 1);
            }
        }

        return paths.back();
    }
};
