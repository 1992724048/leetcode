#include <algorithm>
#include <cstdint>
#include <functional>
#include <limits>
#include <vector>

class Solution {
public:
    auto findMinArrowShots(std::vector<std::vector<int>>& points) -> int {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        const auto by_end = [](const std::vector<int>& point) -> int {
            return point.at(1);
        };
        std::ranges::sort(points, std::less<>{}, by_end);

        int arrows = 0;
        std::int64_t last_arrow = std::numeric_limits<std::int64_t>::min();
        for (const std::vector<int>& point : points) {
            const auto start = static_cast<std::int64_t>(point.at(0));
            if (start > last_arrow) {
                last_arrow = static_cast<std::int64_t>(point.at(1));
                ++arrows;
            }
        }

        return arrows;
    }
};
