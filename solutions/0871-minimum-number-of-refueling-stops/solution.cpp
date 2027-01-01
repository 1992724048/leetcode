#include <cstddef>
#include <queue>
#include <vector>

class Solution {
public:
    auto minRefuelStops(int target, int startFuel, std::vector<std::vector<int>>& stations) -> int {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        if (startFuel >= target) {
            return 0;
        }

        std::priority_queue<int> reachable_fuels;
        long long reach = startFuel;
        std::size_t station_index = 0;
        int stops = 0;

        while (reach < target) {
            while (station_index < stations.size() && static_cast<long long>(stations[station_index][0]) <= reach) {
                reachable_fuels.push(stations[station_index][1]);
                ++station_index;
            }

            if (reachable_fuels.empty()) {
                return -1;
            }

            reach += reachable_fuels.top();
            reachable_fuels.pop();
            ++stops;
        }

        return stops;
    }
};
