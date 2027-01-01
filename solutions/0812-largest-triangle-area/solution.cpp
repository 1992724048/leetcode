#include <algorithm>
#include <cmath>
#include <cstddef>
#include <vector>

class Solution {
public:
    auto largestTriangleArea(std::vector<std::vector<int>>& points) -> double {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        constexpr double half = 0.5;
        const std::size_t count = points.size();
        double largest = 0.0;
        for (std::size_t first = 0; first < count; ++first) {
            for (std::size_t second = first + 1; second < count; ++second) {
                for (std::size_t third = second + 1; third < count; ++third) {
                    const std::vector<int>& point_a = points[first];
                    const std::vector<int>& point_b = points[second];
                    const std::vector<int>& point_c = points[third];
                    const auto cross = static_cast<double>(((point_b[0] - point_a[0]) * (point_c[1] - point_a[1]))
                        - ((point_b[1] - point_a[1]) * (point_c[0] - point_a[0])));
                    largest = std::max(largest, std::abs(cross) * half);
                }
            }
        }

        return largest;
    }
};
