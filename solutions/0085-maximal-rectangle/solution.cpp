#include <algorithm>
#include <cstddef>
#include <span>
#include <vector>

namespace {

auto largest_rectangle_in_histogram(const std::span<const int> heights) -> int {
    std::vector<std::size_t> increasing_stack;
    increasing_stack.reserve(heights.size());

    int best_area = 0;

    for (std::size_t index = 0; index <= heights.size(); ++index) {
        const int current_height = (index < heights.size()) ? heights[index] : 0;
        while (!increasing_stack.empty() && heights[increasing_stack.back()] >= current_height) {
            const int bar_height = heights[increasing_stack.back()];
            increasing_stack.pop_back();

            const std::size_t left_boundary = increasing_stack.empty() ? 0 : increasing_stack.back() + 1;
            const auto width = static_cast<int>(index - left_boundary);
            best_area = std::max(best_area, bar_height * width);
        }

        if (index < heights.size()) {
            increasing_stack.push_back(index);
        }
    }

    return best_area;
}

}  // namespace

class Solution {
public:
    auto maximalRectangle(std::vector<std::vector<char>>& matrix) -> int {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        const std::size_t column_count = matrix.front().size();
        std::vector<int> consecutive_ones(column_count, 0);

        int best_area = 0;

        for (const std::vector<char>& row : matrix) {
            for (std::size_t column = 0; column < column_count; ++column) {
                if (row[column] == '1') {
                    ++consecutive_ones[column];
                } else {
                    consecutive_ones[column] = 0;
                }
            }

            best_area = std::max(best_area, largest_rectangle_in_histogram(consecutive_ones));
        }

        return best_area;
    }
};
