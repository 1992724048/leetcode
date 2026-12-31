#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <vector>

class Solution {
public:
    auto largestRectangleArea(std::vector<int>& heights) -> int {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        std::vector<std::size_t> increasing_stack;
        increasing_stack.reserve(heights.size());

        std::int64_t best_area = 0;

        for (std::size_t index = 0; index <= heights.size(); ++index) {
            const int current_height = (index < heights.size()) ? heights[index] : 0;
            while (!increasing_stack.empty() && heights[increasing_stack.back()] >= current_height) {
                const int bar_height = heights[increasing_stack.back()];
                increasing_stack.pop_back();

                const std::size_t left_boundary = increasing_stack.empty() ? 0 : increasing_stack.back() + 1;
                const auto width = static_cast<std::int64_t>(index - left_boundary);
                best_area = std::max(best_area, static_cast<std::int64_t>(bar_height) * width);
            }

            if (index < heights.size()) {
                increasing_stack.push_back(index);
            }
        }

        return static_cast<int>(best_area);
    }
};
