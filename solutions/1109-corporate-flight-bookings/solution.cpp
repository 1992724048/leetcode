#include <cstddef>
#include <vector>

class Solution {
public:
    auto corpFlightBookings(std::vector<std::vector<int>>& bookings, int flight_count) -> std::vector<int> {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        std::vector<int> difference(static_cast<std::size_t>(flight_count) + 1, 0);
        for (const auto& booking : bookings) {
            difference[static_cast<std::size_t>(booking[0] - 1)] += booking[2];
            difference[static_cast<std::size_t>(booking[1])] -= booking[2];
        }

        std::vector<int> seats(static_cast<std::size_t>(flight_count), 0);
        int running = 0;
        for (std::size_t index = 0; index < seats.size(); ++index) {
            running += difference[index];
            seats[index] = running;
        }

        return seats;
    }
};
