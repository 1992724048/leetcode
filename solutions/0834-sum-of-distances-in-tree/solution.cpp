#include <cstddef>
#include <cstdint>
#include <vector>

class Solution {
public:
    auto sumOfDistancesInTree(int n, std::vector<std::vector<int>>& edges) -> std::vector<int> {  // NOLINT(readability-convert-member-functions-to-static,readability-identifier-length): LeetCode template fixes the non-static member signature and parameter name n
        const auto node_count = static_cast<std::size_t>(n);
        std::vector<std::vector<int>> graph(node_count);
        for (const auto& edge : edges) {
            const int first = edge[0];
            const int second = edge[1];
            graph[static_cast<std::size_t>(first)].push_back(second);
            graph[static_cast<std::size_t>(second)].push_back(first);
        }

        std::vector<int> parent(node_count, -1);
        std::vector<int> depth(node_count, 0);
        std::vector<int> order;
        order.reserve(node_count);
        std::vector<int> stack;
        stack.reserve(node_count);
        stack.push_back(0);

        while (!stack.empty()) {
            const int node = stack.back();
            stack.pop_back();
            order.push_back(node);

            for (const int next : graph[static_cast<std::size_t>(node)]) {
                if (next == parent[static_cast<std::size_t>(node)]) {
                    continue;
                }
                parent[static_cast<std::size_t>(next)] = node;
                depth[static_cast<std::size_t>(next)] = depth[static_cast<std::size_t>(node)] + 1;
                stack.push_back(next);
            }
        }

        std::int64_t root_sum = 0;
        for (const int value : depth) {
            root_sum += value;
        }

        std::vector<int> subtree(node_count, 1);
        for (std::size_t offset = 0; offset < order.size(); ++offset) {
            const int node = order[order.size() - 1 - offset];
            const int parent_node = parent[static_cast<std::size_t>(node)];
            if (parent_node >= 0) {
                subtree[static_cast<std::size_t>(parent_node)] += subtree[static_cast<std::size_t>(node)];
            }
        }

        std::vector<int> answer(node_count, 0);
        answer[0] = static_cast<int>(root_sum);
        for (std::size_t position = 1; position < order.size(); ++position) {
            const int node = order[position];
            const int parent_node = parent[static_cast<std::size_t>(node)];
            answer[static_cast<std::size_t>(node)] =
                answer[static_cast<std::size_t>(parent_node)] + n - (2 * subtree[static_cast<std::size_t>(node)]);
        }

        return answer;
    }
};
