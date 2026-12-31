#include <algorithm>
#include <limits>
#include <set>
#include <utility>
#include <vector>

namespace {

auto toggle_corner(std::set<std::pair<int, int>>& corners, int point_x, int point_y) -> void {  // NOLINT(bugprone-easily-swappable-parameters): the two coordinates are symmetric and only form a point
    const std::pair<int, int> corner{point_x, point_y};
    const auto found = corners.find(corner);
    if (found == corners.end()) {
        corners.insert(corner);
    } else {
        corners.erase(found);
    }
}

}  // namespace

class Solution {
public:
    auto isRectangleCover(std::vector<std::vector<int>>& rectangles) -> bool {  // NOLINT(readability-convert-member-functions-to-static,readability-non-const-parameter): LeetCode template requires a non-static member function with a mutable parameter
        int min_x = std::numeric_limits<int>::max();
        int min_y = std::numeric_limits<int>::max();
        int max_x = std::numeric_limits<int>::min();
        int max_y = std::numeric_limits<int>::min();
        long long total_area = 0;
        std::set<std::pair<int, int>> corners;

        for (const auto& rectangle : rectangles) {
            const int start_x = rectangle.at(0);
            const int start_y = rectangle.at(1);
            const int end_x = rectangle.at(2);
            const int end_y = rectangle.at(3);
            min_x = std::min(min_x, start_x);
            min_y = std::min(min_y, start_y);
            max_x = std::max(max_x, end_x);
            max_y = std::max(max_y, end_y);
            total_area += static_cast<long long>(end_x - start_x) * (end_y - start_y);

            toggle_corner(corners, start_x, start_y);
            toggle_corner(corners, start_x, end_y);
            toggle_corner(corners, end_x, start_y);
            toggle_corner(corners, end_x, end_y);
        }

        const long long bounding_area = static_cast<long long>(max_x - min_x) * (max_y - min_y);
        if (total_area != bounding_area || corners.size() != 4) {
            return false;
        }

        return corners.contains({min_x, min_y}) && corners.contains({min_x, max_y}) && corners.contains({max_x, min_y}) && corners.contains({max_x, max_y});
    }
};
