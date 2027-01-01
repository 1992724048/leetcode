#include <algorithm>
#include <cstddef>
#include <utility>
#include <vector>

class Solution {
public:
    auto kClosest(std::vector<std::vector<int>>& points, int limit) -> std::vector<std::vector<int>> {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        const auto count = static_cast<std::size_t>(limit);
        std::vector<std::pair<long long, std::size_t>> ranked;
        ranked.reserve(points.size());
        for (std::size_t i = 0; i < points.size(); ++i) {
            const long long coord_x = points[i][0];
            const long long coord_y = points[i][1];
            ranked.emplace_back((coord_x * coord_x) + (coord_y * coord_y), i);
        }

        const std::size_t chosen = count < points.size() ? count : points.size();
        if (chosen < ranked.size()) {
            const auto middle = static_cast<std::ptrdiff_t>(chosen);
            std::nth_element(ranked.begin(), ranked.begin() + middle, ranked.end());
        }

        std::vector<std::vector<int>> result;
        result.reserve(chosen);
        for (std::size_t i = 0; i < chosen; ++i) {
            result.push_back(points[ranked[i].second]);
        }

        return result;
    }
};
