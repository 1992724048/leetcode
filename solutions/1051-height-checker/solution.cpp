#include <algorithm>
#include <cstddef>
#include <vector>

class Solution {
public:
    auto heightChecker(std::vector<int>& heights) -> int {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        std::vector<int> sorted_heights = heights;
        std::ranges::sort(sorted_heights);

        int mismatches = 0;
        for (std::size_t index = 0; index < heights.size(); ++index) {
            if (heights[index] != sorted_heights[index]) {
                ++mismatches;
            }
        }

        return mismatches;
    }
};
