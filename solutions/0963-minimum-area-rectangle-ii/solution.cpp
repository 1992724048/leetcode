#include <algorithm>
#include <cstddef>
#include <cstdlib>
#include <map>
#include <tuple>
#include <vector>

namespace {

struct Diagonal {
    int first_end = 0;
    int second_end = 0;
};

auto cross_product(const long long first_x, const long long first_y, const long long second_x, const long long second_y) -> long long {
    return (first_x * second_y) - (first_y * second_x);
}

}  // namespace

class Solution {
public:
    auto minAreaFreeRect(std::vector<std::vector<int>>& points) -> double {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        const int point_count = static_cast<int>(points.size());
        std::map<std::tuple<int, int, long long>, std::vector<Diagonal>> groups;

        for (int first = 0; first < point_count; ++first) {
            for (int second = first + 1; second < point_count; ++second) {
                const int mid_x = points[first][0] + points[second][0];
                const int mid_y = points[first][1] + points[second][1];
                const long long delta_x = static_cast<long long>(points[first][0]) - points[second][0];
                const long long delta_y = static_cast<long long>(points[first][1]) - points[second][1];
                const long long length_sq = (delta_x * delta_x) + (delta_y * delta_y);
                groups[std::tuple{mid_x, mid_y, length_sq}].push_back(Diagonal{.first_end = first, .second_end = second});
            }
        }

        long long best_area = 0;
        bool found_rectangle = false;
        for (const auto& entry : groups) {
            const std::vector<Diagonal>& diagonals = entry.second;
            for (std::size_t first = 0; first < diagonals.size(); ++first) {
                for (std::size_t second = first + 1; second < diagonals.size(); ++second) {
                    const std::vector<int>& corner = points[diagonals[first].first_end];
                    const std::vector<int>& side_one = points[diagonals[second].first_end];
                    const std::vector<int>& side_two = points[diagonals[second].second_end];
                    const long long area = std::abs(cross_product(
                        static_cast<long long>(side_one[0]) - corner[0],
                        static_cast<long long>(side_one[1]) - corner[1],
                        static_cast<long long>(side_two[0]) - corner[0],
                        static_cast<long long>(side_two[1]) - corner[1]));
                    if (area == 0) {
                        continue;
                    }
                    if (!found_rectangle || area < best_area) {
                        best_area = area;
                        found_rectangle = true;
                    }
                }
            }
        }

        return found_rectangle ? static_cast<double>(best_area) : 0.0;
    }
};
