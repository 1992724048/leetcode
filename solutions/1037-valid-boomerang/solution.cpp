#include <cstdint>
#include <vector>

class Solution {
public:
    auto isBoomerang(std::vector<std::vector<int>>& points) -> bool {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        const std::vector<int>& origin = points[0];
        const std::vector<int>& second = points[1];
        const std::vector<int>& third = points[2];

        const auto first_dx = static_cast<std::int64_t>(second[0]) - origin[0];
        const auto first_dy = static_cast<std::int64_t>(second[1]) - origin[1];
        const auto second_dx = static_cast<std::int64_t>(third[0]) - origin[0];
        const auto second_dy = static_cast<std::int64_t>(third[1]) - origin[1];
        return first_dx * second_dy != first_dy * second_dx;
    }
};
