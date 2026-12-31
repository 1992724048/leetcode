#include <algorithm>
#include <cstdint>

class Solution {
public:
    auto computeArea(int ax1, int ay1, int ax2, int ay2, int bx1, int by1, int bx2, int by2) -> int {  // NOLINT(readability-convert-member-functions-to-static, bugprone-easily-swappable-parameters, readability-identifier-length): LeetCode template fixes the non-static member signature and parameter names
        const std::int64_t width_a = static_cast<std::int64_t>(ax2) - ax1;
        const std::int64_t height_a = static_cast<std::int64_t>(ay2) - ay1;
        const std::int64_t width_b = static_cast<std::int64_t>(bx2) - bx1;
        const std::int64_t height_b = static_cast<std::int64_t>(by2) - by1;

        const int overlap_width = std::max(0, std::min(ax2, bx2) - std::max(ax1, bx1));
        const int overlap_height = std::max(0, std::min(ay2, by2) - std::max(ay1, by1));
        const std::int64_t covered_area = (width_a * height_a) + (width_b * height_b)
            - (static_cast<std::int64_t>(overlap_width) * overlap_height);

        return static_cast<int>(covered_area);
    }
};
