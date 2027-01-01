#include <cstddef>
#include <queue>
#include <vector>

class Solution {
public:
    auto eventualSafeNodes(std::vector<std::vector<int>>& graph) -> std::vector<int> {  // NOLINT(readability-convert-member-functions-to-static,performance-unnecessary-value-param): LeetCode template fixes the non-static member signature and parameter type
        const std::size_t node_count = graph.size();
        std::vector<std::vector<int>> predecessors(node_count);
        std::vector<std::size_t> remaining_edges(node_count, 0);

        for (std::size_t node = 0; node < node_count; ++node) {
            remaining_edges[node] = graph[node].size();
            for (const int next_node : graph[node]) {
                predecessors[static_cast<std::size_t>(next_node)].push_back(static_cast<int>(node));
            }
        }

        std::queue<std::size_t> pending;
        for (std::size_t node = 0; node < node_count; ++node) {
            if (remaining_edges[node] == 0) {
                pending.push(node);
            }
        }

        std::vector<char> is_safe(node_count, 0);
        while (!pending.empty()) {
            const std::size_t node = pending.front();
            pending.pop();
            is_safe[node] = 1;
            for (const int predecessor : predecessors[node]) {
                const auto slot = static_cast<std::size_t>(predecessor);
                --remaining_edges[slot];
                if (remaining_edges[slot] == 0) {
                    pending.push(slot);
                }
            }
        }

        std::vector<int> result;
        for (std::size_t node = 0; node < node_count; ++node) {
            if (is_safe[node] != 0) {
                result.push_back(static_cast<int>(node));
            }
        }

        return result;
    }
};
