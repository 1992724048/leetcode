#include <algorithm>
#include <cstddef>
#include <vector>

class Solution {
public:
    auto imageSmoother(std::vector<std::vector<int>>& img) -> std::vector<std::vector<int>> {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        const std::size_t rows = img.size();
        const std::size_t cols = img.front().size();
        std::vector<std::vector<int>> smoothed(rows, std::vector<int>(cols, 0));

        for (std::size_t row = 0; row < rows; ++row) {
            for (std::size_t col = 0; col < cols; ++col) {
                const std::size_t row_begin = row > 0 ? row - 1 : 0;
                const std::size_t row_end = std::min(row + 1, rows - 1);
                const std::size_t col_begin = col > 0 ? col - 1 : 0;
                const std::size_t col_end = std::min(col + 1, cols - 1);

                int sum = 0;
                int count = 0;
                for (std::size_t neighbor_row = row_begin; neighbor_row <= row_end; ++neighbor_row) {
                    for (std::size_t neighbor_col = col_begin; neighbor_col <= col_end; ++neighbor_col) {
                        sum += img[neighbor_row][neighbor_col];
                        ++count;
                    }
                }

                smoothed[row][col] = sum / count;
            }
        }

        return smoothed;
    }
};
