#include <algorithm>
#include <vector>

class Solution {
public:
    auto merge(std::vector<std::vector<int>>& intervals) -> std::vector<std::vector<int>> {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        std::ranges::sort(intervals);

        std::vector<std::vector<int>> merged;
        merged.reserve(intervals.size());

        for (const auto& interval : intervals) {
            if (!merged.empty() && interval.at(0) <= merged.back().at(1)) {
                merged.back().at(1) = std::max(merged.back().at(1), interval.at(1));
                continue;
            }

            merged.push_back(interval);
        }

        return merged;
    }
};
