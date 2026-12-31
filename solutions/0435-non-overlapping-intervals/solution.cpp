#include <algorithm>
#include <cstddef>
#include <functional>
#include <limits>
#include <vector>

class Solution {
public:
    auto eraseOverlapIntervals(std::vector<std::vector<int>>& intervals) -> int {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        const auto by_end = [](const std::vector<int>& interval) -> int {
            return interval.at(1);
        };
        std::ranges::sort(intervals, std::less<>{}, by_end);

        int last_end = std::numeric_limits<int>::min();
        std::size_t kept = 0;

        for (const std::vector<int>& interval : intervals) {
            if (interval.at(0) >= last_end) {
                last_end = interval.at(1);
                ++kept;
            }
        }

        return static_cast<int>(intervals.size() - kept);
    }
};
