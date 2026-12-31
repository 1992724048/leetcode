#include <cstddef>
#include <utility>
#include <vector>

class Solution {
public:
    auto generate(int num_rows) -> std::vector<std::vector<int>> {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        std::vector<std::vector<int>> triangle;
        triangle.reserve(static_cast<std::size_t>(num_rows));

        for (int row_index = 0; row_index < num_rows; ++row_index) {
            const auto row_size = static_cast<std::size_t>(row_index) + 1;
            std::vector<int> row(row_size, 1);

            if (!triangle.empty()) {
                const std::vector<int>& previous = triangle.back();

                for (std::size_t col = 1; col + 1 < row_size; ++col) {
                    row.at(col) = previous.at(col - 1) + previous.at(col);
                }
            }

            triangle.push_back(std::move(row));
        }

        return triangle;
    }
};
