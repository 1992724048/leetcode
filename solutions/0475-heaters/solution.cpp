#include <algorithm>
#include <iterator>
#include <limits>
#include <vector>

class Solution {
public:
    auto findRadius(std::vector<int>& houses, std::vector<int>& heaters) -> int {  // NOLINT(readability-convert-member-functions-to-static,bugprone-easily-swappable-parameters): LeetCode template requires a non-static member function with the (houses, heaters) parameter order
        std::ranges::sort(heaters);
        int radius = 0;

        for (const int house : houses) {
            const auto next = std::ranges::lower_bound(heaters, house);
            int distance = std::numeric_limits<int>::max();
            if (next != heaters.end()) {
                distance = std::min(distance, *next - house);
            }
            if (next != heaters.begin()) {
                distance = std::min(distance, house - *std::prev(next));
            }
            radius = std::max(radius, distance);
        }

        return radius;
    }
};
