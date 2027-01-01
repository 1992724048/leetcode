#include <cstddef>
#include <queue>
#include <vector>

class Solution {
public:
    auto isBipartite(std::vector<std::vector<int>>& graph) -> bool {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        const std::size_t node_count = graph.size();
        std::vector<int> colors(node_count, -1);
        std::queue<std::size_t> pending;

        for (std::size_t start = 0; start < node_count; ++start) {
            if (colors[start] != -1) {
                continue;
            }

            colors[start] = 0;
            pending.push(start);
            while (!pending.empty()) {
                const std::size_t node = pending.front();
                pending.pop();
                for (const int neighbor_value : graph[node]) {
                    const auto neighbor = static_cast<std::size_t>(neighbor_value);
                    if (colors[neighbor] == -1) {
                        colors[neighbor] = 1 - colors[node];
                        pending.push(neighbor);
                    } else if (colors[neighbor] == colors[node]) {
                        return false;
                    }
                }
            }
        }

        return true;
    }
};
