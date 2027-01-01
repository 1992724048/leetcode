#include <algorithm>
#include <cstdint>
#include <functional>
#include <limits>
#include <queue>
#include <utility>
#include <vector>

class Solution {
public:
    auto reachableNodes(std::vector<std::vector<int>>& edges, int max_moves, int node_count) -> int {  // NOLINT(readability-convert-member-functions-to-static,bugprone-easily-swappable-parameters): LeetCode template fixes the non-static member signature and parameter order
        std::vector<std::vector<std::pair<int, int>>> graph(static_cast<std::size_t>(node_count));
        for (const std::vector<int>& edge : edges) {
            const int from_node = edge[0];
            const int to_node = edge[1];
            const int weight = edge[2] + 1;
            graph[static_cast<std::size_t>(from_node)].emplace_back(to_node, weight);
            graph[static_cast<std::size_t>(to_node)].emplace_back(from_node, weight);
        }

        constexpr std::int64_t infinity = std::numeric_limits<std::int64_t>::max();
        const std::int64_t move_budget = max_moves;

        std::vector<std::int64_t> distance(static_cast<std::size_t>(node_count), infinity);
        using State = std::pair<std::int64_t, int>;
        std::priority_queue<State, std::vector<State>, std::greater<>> frontier;
        distance[0] = 0;
        frontier.emplace(0, 0);

        while (!frontier.empty()) {
            const auto [current_distance, node] = frontier.top();
            frontier.pop();
            if (current_distance > distance[static_cast<std::size_t>(node)]) {
                continue;
            }

            for (const auto& [neighbor, weight] : graph[static_cast<std::size_t>(node)]) {
                const std::int64_t next_distance = current_distance + weight;
                if (next_distance < distance[static_cast<std::size_t>(neighbor)]) {
                    distance[static_cast<std::size_t>(neighbor)] = next_distance;
                    frontier.emplace(next_distance, neighbor);
                }
            }
        }

        std::int64_t total = 0;
        for (const std::int64_t value : distance) {
            if (value <= move_budget) {
                ++total;
            }
        }

        for (const std::vector<int>& edge : edges) {
            const int from_node = edge[0];
            const int to_node = edge[1];
            const std::int64_t subdivider_count = edge[2];
            const std::int64_t from_budget = std::max<std::int64_t>(0, move_budget - distance[static_cast<std::size_t>(from_node)]);
            const std::int64_t to_budget = std::max<std::int64_t>(0, move_budget - distance[static_cast<std::size_t>(to_node)]);
            total += std::min(subdivider_count, from_budget + to_budget);
        }

        return static_cast<int>(total);
    }
};
