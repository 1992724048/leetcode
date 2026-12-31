#include <cstddef>
#include <vector>

class Solution {
public:
    auto matrixReshape(std::vector<std::vector<int>>& mat, int r, int c) -> std::vector<std::vector<int>> {  // NOLINT(readability-convert-member-functions-to-static,readability-identifier-length,bugprone-easily-swappable-parameters): LeetCode template requires a non-static member function and parameter names r and c
        const auto new_rows = static_cast<std::size_t>(r);
        const auto new_cols = static_cast<std::size_t>(c);
        const std::size_t old_cols = mat.at(0).size();
        if (mat.size() * old_cols != new_rows * new_cols) {
            return mat;
        }

        std::vector<std::vector<int>> reshaped(new_rows, std::vector<int>(new_cols));
        std::size_t flat_index = 0;
        for (std::size_t row = 0; row < new_rows; ++row) {
            for (std::size_t col = 0; col < new_cols; ++col) {
                reshaped.at(row).at(col) = mat.at(flat_index / old_cols).at(flat_index % old_cols);
                ++flat_index;
            }
        }

        return reshaped;
    }
};
