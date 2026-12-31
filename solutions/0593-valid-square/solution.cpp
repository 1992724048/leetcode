#include <algorithm>
#include <array>
#include <cstddef>
#include <vector>

namespace {

using Point = std::array<long long, 2>;

constexpr std::size_t point_count = 4;
constexpr std::size_t pair_count = 6;
constexpr std::size_t last_side_index = 3;
constexpr std::size_t first_diagonal_index = 4;
constexpr std::size_t last_diagonal_index = 5;
constexpr long long diagonal_ratio = 2;

auto squared_distance(const Point& first, const Point& second) -> long long {
    const long long delta_x = first.at(0) - second.at(0);
    const long long delta_y = first.at(1) - second.at(1);

    return (delta_x * delta_x) + (delta_y * delta_y);
}

}  // namespace

class Solution {
public:
    auto validSquare(std::vector<int>& point1, std::vector<int>& point2, std::vector<int>& point3, std::vector<int>& point4) -> bool {  // NOLINT(readability-convert-member-functions-to-static,bugprone-easily-swappable-parameters): LeetCode template requires a non-static member function with four point parameters
        const std::array<Point, point_count> points{
            Point{point1.at(0), point1.at(1)}, Point{point2.at(0), point2.at(1)},
            Point{point3.at(0), point3.at(1)}, Point{point4.at(0), point4.at(1)}};

        std::array<long long, pair_count> distances{};
        std::size_t index = 0;
        for (std::size_t i = 0; i < points.size(); ++i) {
            for (std::size_t j = i + 1; j < points.size(); ++j) {
                distances.at(index) = squared_distance(points.at(i), points.at(j));
                ++index;
            }
        }

        std::ranges::sort(distances);
        return (distances.at(0) > 0) && (distances.at(0) == distances.at(last_side_index)) &&
               (distances.at(first_diagonal_index) == distances.at(last_diagonal_index)) &&
               (distances.at(first_diagonal_index) == (diagonal_ratio * distances.at(0)));
    }
};
