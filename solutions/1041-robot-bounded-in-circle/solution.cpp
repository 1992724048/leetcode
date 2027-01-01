#include <array>
#include <cstddef>
#include <string>
#include <utility>

class Solution {
public:
    auto isRobotBounded(std::string instructions) -> bool {  // NOLINT(readability-convert-member-functions-to-static,performance-unnecessary-value-param): LeetCode template requires a non-static member function with a by-value parameter
        constexpr std::size_t kDirectionCount = 4;
        constexpr std::array<std::pair<int, int>, kDirectionCount> kDirections{{{0, 1}, {1, 0}, {0, -1}, {-1, 0}}};

        int x_coord = 0;
        int y_coord = 0;
        std::size_t heading = 0;
        for (const char command : instructions) {
            if (command == 'G') {
                x_coord += kDirections.at(heading).first;
                y_coord += kDirections.at(heading).second;
            } else if (command == 'L') {
                heading = (heading + kDirectionCount - 1) % kDirectionCount;
            } else {
                heading = (heading + 1) % kDirectionCount;
            }
        }

        return (x_coord == 0 && y_coord == 0) || heading != 0;
    }
};
