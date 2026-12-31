#include <cstddef>
#include <cstdint>
#include <unordered_map>
#include <vector>

class Solution {
public:
    auto numberOfBoomerangs(std::vector<std::vector<int>>& points) -> int {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        int total = 0;

        for (const std::vector<int>& origin : points) {
            std::unordered_map<std::int64_t, int> distance_counts;
            distance_counts.reserve(points.size() * 2);
            for (const std::vector<int>& target : points) {
                const auto delta_x = static_cast<std::int64_t>(origin.at(0)) - static_cast<std::int64_t>(target.at(0));
                const auto delta_y = static_cast<std::int64_t>(origin.at(1)) - static_cast<std::int64_t>(target.at(1));
                ++distance_counts[(delta_x * delta_x) + (delta_y * delta_y)];
            }

            for (const auto& entry : distance_counts) {
                const int count = entry.second;
                total += count * (count - 1);
            }
        }

        return total;
    }
};
