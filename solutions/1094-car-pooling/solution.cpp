#include <array>
#include <cstddef>
#include <vector>

class Solution {
public:
    auto carPooling(std::vector<std::vector<int>>& trips, int capacity) -> bool {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        constexpr std::size_t max_location = 1000;
        std::array<int, max_location + 1> passenger_change{};
        for (const auto& trip : trips) {
            passenger_change.at(static_cast<std::size_t>(trip[1])) += trip[0];
            passenger_change.at(static_cast<std::size_t>(trip[2])) -= trip[0];
        }

        int onboard = 0;
        for (const int change : passenger_change) {
            onboard += change;
            if (onboard > capacity) {
                return false;
            }
        }

        return true;
    }
};
