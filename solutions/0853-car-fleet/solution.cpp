#include <algorithm>
#include <cstddef>
#include <numeric>
#include <vector>

class Solution {
public:
    auto carFleet(int target, std::vector<int>& position, std::vector<int>& speed) -> int {  // NOLINT(readability-convert-member-functions-to-static,bugprone-easily-swappable-parameters): LeetCode template requires a non-static member function with these fixed parameters
        const std::size_t count = position.size();
        std::vector<std::size_t> order(count);
        std::iota(order.begin(), order.end(), std::size_t{0});
        std::ranges::sort(order, [&position](std::size_t left, std::size_t right) -> bool {
            return position[left] > position[right];
        });

        int fleets = 0;
        long long slowest_numerator = 0;
        long long slowest_denominator = 1;
        for (const std::size_t index : order) {
            const auto distance = static_cast<long long>(target - position[index]);
            const auto car_speed = static_cast<long long>(speed[index]);
            if (distance * slowest_denominator > slowest_numerator * car_speed) {
                ++fleets;
                slowest_numerator = distance;
                slowest_denominator = car_speed;
            }
        }

        return fleets;
    }
};
