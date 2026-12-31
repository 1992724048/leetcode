#include <algorithm>
#include <cstddef>
#include <limits>
#include <unordered_map>
#include <vector>

class Solution {
public:
    auto findShortestSubArray(std::vector<int>& nums) -> int {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        struct ValueStats {
            int count = 0;
            int first = 0;
            int last = 0;
        };

        std::unordered_map<int, ValueStats> stats_by_value;
        stats_by_value.reserve(nums.size());
        int degree = 0;

        for (std::size_t index = 0; index < nums.size(); ++index) {
            ValueStats& stats = stats_by_value[nums[index]];
            if (stats.count == 0) {
                stats.first = static_cast<int>(index);
            }
            ++stats.count;
            stats.last = static_cast<int>(index);
            degree = std::max(degree, stats.count);
        }

        int shortest = std::numeric_limits<int>::max();
        for (const auto& entry : stats_by_value) {
            const ValueStats& stats = entry.second;
            if (stats.count == degree) {
                shortest = std::min(shortest, stats.last - stats.first + 1);
            }
        }

        return shortest;
    }
};
