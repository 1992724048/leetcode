#include <algorithm>
#include <array>
#include <cstddef>
#include <unordered_set>
#include <vector>

namespace {

constexpr int coordinate_offset = 100000;
constexpr unsigned int key_shift_bits = 32;

// NOLINTNEXTLINE(bugprone-easily-swappable-parameters): both coordinates always come from the same grid point
auto position_key(int horizontal, int vertical) -> long long {
    const auto shifted_horizontal = static_cast<unsigned long long>(static_cast<long long>(horizontal) + coordinate_offset);
    const auto shifted_vertical = static_cast<unsigned long long>(static_cast<long long>(vertical) + coordinate_offset);
    return static_cast<long long>((shifted_horizontal << key_shift_bits) | shifted_vertical);
}

}  // namespace

class Solution {
public:
    auto robotSim(std::vector<int>& commands, std::vector<std::vector<int>>& obstacles) -> int {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        std::unordered_set<long long> blocked;
        blocked.reserve(obstacles.size());
        for (const auto& obstacle : obstacles) {
            blocked.insert(position_key(obstacle[0], obstacle[1]));
        }

        constexpr std::array<int, 4> step_x{0, 1, 0, -1};
        constexpr std::array<int, 4> step_y{1, 0, -1, 0};
        std::size_t facing = 0;  // north, east, south, west
        int position_x = 0;
        int position_y = 0;
        long long farthest = 0;

        for (const int command : commands) {
            if (command == -2) {
                facing = (facing + 3) % 4;
                continue;
            }

            if (command == -1) {
                facing = (facing + 1) % 4;
                continue;
            }

            for (int step = 0; step < command; ++step) {
                const int next_x = position_x + step_x[facing];  // NOLINT(cppcoreguidelines-pro-bounds-constant-array-index): facing is bounded to 0..3 by the modulo updates above
                const int next_y = position_y + step_y[facing];  // NOLINT(cppcoreguidelines-pro-bounds-constant-array-index): facing is bounded to 0..3 by the modulo updates above
                if (blocked.contains(position_key(next_x, next_y))) {
                    break;
                }
                position_x = next_x;
                position_y = next_y;
            }

            const long long distance = (1LL * position_x * position_x) + (1LL * position_y * position_y);
            farthest = std::max(farthest, distance);
        }

        return static_cast<int>(farthest);
    }
};
