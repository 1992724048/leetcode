#include <algorithm>
#include <cstddef>
#include <vector>

class Solution {
public:
    auto insert(std::vector<std::vector<int>>& intervals, std::vector<int>& newInterval) -> std::vector<std::vector<int>> {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        const int new_start = newInterval.at(0);
        const int new_end = newInterval.at(1);

        std::vector<std::vector<int>> merged;
        merged.reserve(intervals.size() + 1);

        std::size_t index = 0;
        while (index < intervals.size() && intervals.at(index).at(1) < new_start) {
            merged.push_back(intervals.at(index));
            ++index;
        }

        int merged_start = new_start;
        int merged_end = new_end;
        while (index < intervals.size() && intervals.at(index).at(0) <= merged_end) {
            merged_start = std::min(merged_start, intervals.at(index).at(0));
            merged_end = std::max(merged_end, intervals.at(index).at(1));
            ++index;
        }

        merged.push_back({merged_start, merged_end});

        while (index < intervals.size()) {
            merged.push_back(intervals.at(index));
            ++index;
        }

        return merged;
    }
};
