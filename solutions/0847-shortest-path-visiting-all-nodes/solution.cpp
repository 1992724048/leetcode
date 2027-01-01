#include <cstddef>
#include <cstdint>
#include <utility>
#include <vector>

class Solution {
public:
    auto shortestPathLength(std::vector<std::vector<int>>& graph) -> int {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        const int count = static_cast<int>(graph.size());
        if (count == 1) {
            return 0;
        }

        const std::uint32_t full_mask = (std::uint32_t{1} << static_cast<unsigned>(count)) - 1U;
        const std::size_t state_count = std::size_t{1} << static_cast<unsigned>(count);
        std::vector<std::vector<int>> distance(state_count, std::vector<int>(static_cast<std::size_t>(count), -1));
        std::vector<std::pair<std::uint32_t, int>> pending;
        for (int start = 0; start < count; ++start) {
            const std::uint32_t initial_mask = std::uint32_t{1} << static_cast<unsigned>(start);
            distance[initial_mask][start] = 0;
            pending.emplace_back(initial_mask, start);
        }

        std::size_t head = 0;
        while (head < pending.size()) {
            const auto [mask, node] = pending[head];
            ++head;
            const int steps = distance[mask][node];
            if (mask == full_mask) {
                return steps;
            }

            for (const int next : graph[node]) {
                const std::uint32_t next_mask = mask | (std::uint32_t{1} << static_cast<unsigned>(next));
                if (distance[next_mask][next] == -1) {
                    distance[next_mask][next] = steps + 1;
                    pending.emplace_back(next_mask, next);
                }
            }
        }

        return 0;
    }
};
