#include <algorithm>
#include <cstddef>
#include <limits>
#include <string>
#include <utility>
#include <vector>

class Solution {
public:
    auto findRotateSteps(std::string ring, std::string key) -> int {  // NOLINT(readability-convert-member-functions-to-static,performance-unnecessary-value-param): LeetCode template requires a non-static member function with by-value string parameters
        const std::size_t ring_size = ring.size();
        const int unreachable = std::numeric_limits<int>::max() / 2;

        std::vector<int> costs(ring_size, unreachable);
        for (std::size_t position = 0; position < ring_size; ++position) {
            if (ring.at(position) == key.front()) {
                costs.at(position) = static_cast<int>(std::min(position, ring_size - position)) + 1;
            }
        }

        for (std::size_t key_index = 1; key_index < key.size(); ++key_index) {
            std::vector<int> next_costs(ring_size, unreachable);

            for (std::size_t target = 0; target < ring_size; ++target) {
                if (ring.at(target) != key.at(key_index)) {
                    continue;
                }

                for (std::size_t source = 0; source < ring_size; ++source) {
                    if (costs.at(source) == unreachable) {
                        continue;
                    }

                    const std::size_t distance = target > source ? target - source : source - target;
                    const int rotation_steps = static_cast<int>(std::min(distance, ring_size - distance)) + 1;
                    next_costs.at(target) = std::min(next_costs.at(target), costs.at(source) + rotation_steps);
                }
            }

            costs = std::move(next_costs);
        }

        return *std::ranges::min_element(costs);
    }
};
