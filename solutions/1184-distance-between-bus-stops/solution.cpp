#include <algorithm>
#include <cstddef>
#include <numeric>
#include <vector>

class Solution {
public:
    auto distanceBetweenBusStops(std::vector<int>& distance, int start, int destination) -> int {  // NOLINT(readability-convert-member-functions-to-static,bugprone-easily-swappable-parameters): LeetCode template fixes the non-static member signature and parameter order
        if (start > destination) {
            std::swap(start, destination);
        }

        int clockwise = 0;
        for (int index = start; index < destination; ++index) {
            clockwise += distance[static_cast<std::size_t>(index)];
        }

        const int total = std::accumulate(distance.begin(), distance.end(), 0);
        return std::min(clockwise, total - clockwise);
    }
};
