#include <algorithm>
#include <array>
#include <cstddef>
#include <set>
#include <utility>
#include <vector>

namespace {

using Point = std::array<int, 2>;

auto cross(const Point& origin, const Point& first, const Point& second) -> long long {
    const long long dx_first = first[0] - origin[0];
    const long long dy_first = first[1] - origin[1];
    const long long dx_second = second[0] - origin[0];
    const long long dy_second = second[1] - origin[1];

    return (dx_first * dy_second) - (dy_first * dx_second);
}

auto append_half_hull(const std::vector<Point>& ordered, std::vector<Point>& hull) -> void {
    for (const Point& point : ordered) {
        while (hull.size() >= 2 && cross(hull[hull.size() - 2], hull.back(), point) < 0) {
            hull.pop_back();
        }

        hull.push_back(point);
    }
}

}  // namespace

class Solution {
public:
    auto outerTrees(std::vector<std::vector<int>>& trees) -> std::vector<std::vector<int>> {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        std::vector<Point> points;
        points.reserve(trees.size());
        for (const std::vector<int>& tree : trees) {
            points.push_back(Point{tree[0], tree[1]});
        }

        std::ranges::sort(points);

        std::vector<Point> forward = points;
        std::vector<Point> backward = points;
        std::ranges::reverse(backward);

        std::vector<Point> hull;
        append_half_hull(forward, hull);
        append_half_hull(backward, hull);

        const std::set<Point> perimeter(hull.begin(), hull.end());

        std::vector<std::vector<int>> result;
        result.reserve(perimeter.size());
        for (const Point& point : perimeter) {
            result.push_back(std::vector<int>{point[0], point[1]});
        }

        return result;
    }
};
