#include <algorithm>
#include <cstddef>
#include <functional>
#include <limits>
#include <queue>
#include <utility>
#include <vector>

class Solution {
public:
    auto networkDelayTime(std::vector<std::vector<int>>& times, int n, int k) -> int {  // NOLINT(readability-convert-member-functions-to-static,readability-identifier-length,bugprone-easily-swappable-parameters): LeetCode template fixes the non-static member signature and parameter names
        std::vector<std::vector<std::pair<int, int>>> graph(static_cast<std::size_t>(n) + 1);
        for (const auto& edge : times) {
            graph[static_cast<std::size_t>(edge[0])].emplace_back(edge[1], edge[2]);
        }

        const int infinity = std::numeric_limits<int>::max();
        std::vector<int> distance(static_cast<std::size_t>(n) + 1, infinity);
        using State = std::pair<int, int>;
        std::priority_queue<State, std::vector<State>, std::greater<>> pending;
        distance[static_cast<std::size_t>(k)] = 0;
        pending.emplace(0, k);

        while (!pending.empty()) {
            const auto [current_distance, node] = pending.top();
            pending.pop();
            if (current_distance > distance[static_cast<std::size_t>(node)]) {
                continue;
            }

            for (const auto& [neighbor, weight] : graph[static_cast<std::size_t>(node)]) {
                const int candidate = current_distance + weight;
                if (candidate < distance[static_cast<std::size_t>(neighbor)]) {
                    distance[static_cast<std::size_t>(neighbor)] = candidate;
                    pending.emplace(candidate, neighbor);
                }
            }
        }

        int answer = 0;
        for (int node = 1; node <= n; ++node) {
            const int arrival = distance[static_cast<std::size_t>(node)];
            if (arrival == infinity) {
                return -1;
            }
            answer = std::max(answer, arrival);
        }

        return answer;
    }
};
