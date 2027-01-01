#include <cstddef>
#include <vector>

class Solution {
public:
    auto spiralMatrixIII(int row_count, int column_count, int start_row, int start_column) -> std::vector<std::vector<int>> {  // NOLINT(readability-convert-member-functions-to-static,bugprone-easily-swappable-parameters): LeetCode template fixes the non-static member signature and parameter order
        const std::size_t cell_count = static_cast<std::size_t>(row_count) * static_cast<std::size_t>(column_count);
        std::vector<std::vector<int>> visited;
        visited.reserve(cell_count);

        int row = start_row;
        int column = start_column;
        visited.push_back({row, column});

        int direction = 0;
        int run_length = 1;
        while (visited.size() < cell_count) {
            for (int repeat = 0; repeat < 2; ++repeat) {
                for (int step = 0; step < run_length; ++step) {
                    if (direction == 0) {
                        ++column;
                    } else if (direction == 1) {
                        ++row;
                    } else if (direction == 2) {
                        --column;
                    } else {
                        --row;
                    }

                    if (row >= 0 && row < row_count && column >= 0 && column < column_count) {
                        visited.push_back({row, column});
                        if (visited.size() == cell_count) {
                            return visited;
                        }
                    }
                }
                direction = (direction + 1) % 4;
            }
            ++run_length;
        }

        return visited;
    }
};
