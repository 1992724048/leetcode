#include <cstddef>
#include <queue>
#include <utility>
#include <vector>

class Solution {
public:
    auto shortestAlternatingPaths(int n, std::vector<std::vector<int>>& red_edges, std::vector<std::vector<int>>& blue_edges) -> std::vector<int> {  // NOLINT(readability-convert-member-functions-to-static,readability-identifier-length,bugprone-easily-swappable-parameters): LeetCode template requires a non-static member function with fixed parameter name and order
        constexpr int red = 0;
        constexpr int blue = 1;
        const auto node_count = static_cast<std::size_t>(n);
        std::vector<std::vector<std::vector<int>>> graph(2, std::vector<std::vector<int>>(node_count));

        for (const std::vector<int>& edge : red_edges) {
            graph[red][static_cast<std::size_t>(edge[0])].push_back(edge[1]);
        }
        for (const std::vector<int>& edge : blue_edges) {
            graph[blue][static_cast<std::size_t>(edge[0])].push_back(edge[1]);
        }

        std::vector<std::vector<int>> distance(node_count, std::vector<int>(2, -1));
        std::queue<std::pair<int, int>> pending;
        distance[0][red] = 0;
        distance[0][blue] = 0;
        pending.emplace(0, red);
        pending.emplace(0, blue);

        while (!pending.empty()) {
            const auto [node, next_color] = pending.front();
            pending.pop();
            const int following_color = 1 - next_color;
            const auto node_slot = static_cast<std::size_t>(node);
            for (const int next : graph[static_cast<std::size_t>(next_color)][node_slot]) {
                const auto next_slot = static_cast<std::size_t>(next);
                int& next_distance = distance[next_slot][static_cast<std::size_t>(following_color)];
                if (next_distance == -1) {
                    next_distance = distance[node_slot][static_cast<std::size_t>(next_color)] + 1;
                    pending.emplace(next, following_color);
                }
            }
        }

        std::vector<int> answer(node_count, -1);
        for (int node = 0; node < n; ++node) {
            const auto node_slot = static_cast<std::size_t>(node);
            const int red_distance = distance[node_slot][red];
            const int blue_distance = distance[node_slot][blue];
            if (red_distance != -1 && blue_distance != -1) {
                answer[node_slot] = red_distance < blue_distance ? red_distance : blue_distance;
            } else if (red_distance != -1) {
                answer[node_slot] = red_distance;
            } else if (blue_distance != -1) {
                answer[node_slot] = blue_distance;
            }
        }

        return answer;
    }
};
