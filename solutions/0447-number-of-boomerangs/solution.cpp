#include <cstddef>
#include <cstdint>
#include <vector>

namespace {

struct Coordinate {
    int x;
    int y;
};

struct DistanceSlot {
    std::uint32_t key;
    int count;
    std::uint32_t stamp;
};

constexpr std::uint32_t HASH_MULTIPLIER = 2654435761U;
constexpr std::size_t MIN_TABLE_SIZE = 16;
constexpr std::size_t SLOTS_PER_POINT = 16;

}  // namespace

class Solution {
public:
    auto numberOfBoomerangs(std::vector<std::vector<int>>& points) -> int {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        const std::size_t point_count = points.size();
        if (point_count < 3) {
            return 0;
        }

        std::vector<Coordinate> coords(point_count);
        for (std::size_t i = 0; i < point_count; ++i) {
            coords[i] = Coordinate{.x = points[i][0], .y = points[i][1]};
        }

        std::size_t table_size = MIN_TABLE_SIZE;
        const std::size_t required_slots = (point_count * SLOTS_PER_POINT) + 1;
        while (table_size < required_slots) {
            table_size *= 2;
        }
        const std::size_t mask = table_size - 1;

        std::vector<DistanceSlot> table(table_size, DistanceSlot{.key = 0, .count = 0, .stamp = 0});

        int total = 0;
        std::uint32_t generation = 0;

        for (const Coordinate& origin : coords) {
            ++generation;

            for (const Coordinate& target : coords) {
                const auto delta_x = static_cast<std::int64_t>(origin.x) - target.x;
                const auto delta_y = static_cast<std::int64_t>(origin.y) - target.y;
                const auto distance = static_cast<std::uint32_t>((delta_x * delta_x) + (delta_y * delta_y));

                const auto hash = (static_cast<std::uint64_t>(distance) * HASH_MULTIPLIER) >> 32U;
                std::size_t index = static_cast<std::size_t>(hash) & mask;
                for (;;) {
                    DistanceSlot& slot = table[index];
                    if (slot.stamp != generation) {
                        slot.stamp = generation;
                        slot.key = distance;
                        slot.count = 1;
                        break;
                    }
                    if (slot.key == distance) {
                        total += slot.count * 2;
                        ++slot.count;
                        break;
                    }
                    index = (index + 1) & mask;
                }
            }
        }

        return total;
    }
};
