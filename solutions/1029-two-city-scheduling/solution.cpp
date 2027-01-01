#include <algorithm>
#include <cstddef>
#include <vector>

class Solution {
public:
    auto twoCitySchedCost(std::vector<std::vector<int>>& costs) -> int {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        const std::size_t person_count = costs.size();
        std::vector<std::size_t> order(person_count);
        for (std::size_t index = 0; index < person_count; ++index) {
            order[index] = index;
        }
        std::ranges::sort(order, [&costs](std::size_t lhs, std::size_t rhs) -> bool {
            return costs[lhs][0] - costs[lhs][1] < costs[rhs][0] - costs[rhs][1];
        });

        const std::size_t half = person_count / 2;
        int total = 0;
        for (std::size_t rank = 0; rank < person_count; ++rank) {
            const auto& cost = costs[order[rank]];
            total += rank < half ? cost[0] : cost[1];
        }

        return total;
    }
};
