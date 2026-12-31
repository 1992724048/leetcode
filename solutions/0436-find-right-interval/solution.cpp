#include <algorithm>
#include <cstddef>
#include <utility>
#include <vector>

class Solution {
public:
    auto findRightInterval(std::vector<std::vector<int>>& intervals) -> std::vector<int> {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        const std::size_t count = intervals.size();

        std::vector<std::pair<int, std::size_t>> starts;
        starts.reserve(count);
        for (std::size_t index = 0; index < count; ++index) {
            starts.emplace_back(intervals.at(index).at(0), index);
        }
        std::ranges::sort(starts);

        std::vector<int> right_indices(count, -1);
        for (std::size_t index = 0; index < count; ++index) {
            const int end_point = intervals.at(index).at(1);
            const auto candidate = std::ranges::lower_bound(starts, std::pair{end_point, std::size_t{0}});
            if (candidate != starts.end()) {
                right_indices.at(index) = static_cast<int>(candidate->second);
            }
        }

        return right_indices;
    }
};
