#include <cstddef>
#include <vector>

class NumMatrix {
public:
    explicit NumMatrix(std::vector<std::vector<int>>& matrix) {
        const std::size_t row_count = matrix.size();
        const std::size_t column_count = row_count == 0 ? 0 : matrix.front().size();
        prefix_.assign(row_count + 1, std::vector<long long>(column_count + 1, 0));

        for (std::size_t row = 0; row < row_count; ++row) {
            for (std::size_t column = 0; column < column_count; ++column) {
                prefix_[row + 1][column + 1] = static_cast<long long>(matrix[row][column])
                    + prefix_[row][column + 1] + prefix_[row + 1][column] - prefix_[row][column];
            }
        }
    }

    auto sumRegion(int row1, int col1, int row2, int col2) -> int {  // NOLINT(bugprone-easily-swappable-parameters): LeetCode template fixes the coordinate parameter order
        const auto top = static_cast<std::size_t>(row1);
        const auto left = static_cast<std::size_t>(col1);
        const auto bottom = static_cast<std::size_t>(row2) + 1;
        const auto right = static_cast<std::size_t>(col2) + 1;
        const long long total = prefix_[bottom][right] - prefix_[top][right]
            - prefix_[bottom][left] + prefix_[top][left];
        return static_cast<int>(total);
    }

private:
    std::vector<std::vector<long long>> prefix_;
};
