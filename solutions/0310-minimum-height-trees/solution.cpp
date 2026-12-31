#include <cstddef>
#include <utility>
#include <vector>

class Solution {
public:
    auto findMinHeightTrees(int n, std::vector<std::vector<int>>& edges) -> std::vector<int> {  // NOLINT(readability-convert-member-functions-to-static, readability-identifier-length): LeetCode template fixes the non-static member signature and parameter name
        if (n <= 2) {
            std::vector<int> roots(static_cast<std::size_t>(n));
            for (int node = 0; node < n; ++node) {
                roots[static_cast<std::size_t>(node)] = node;
            }
            return roots;
        }

        std::vector<std::vector<int>> graph(static_cast<std::size_t>(n));
        std::vector<int> degree(static_cast<std::size_t>(n), 0);
        for (const std::vector<int>& edge : edges) {
            const int first = edge[0];
            const int second = edge[1];
            graph[static_cast<std::size_t>(first)].push_back(second);
            graph[static_cast<std::size_t>(second)].push_back(first);
            degree[static_cast<std::size_t>(first)] += 1;
            degree[static_cast<std::size_t>(second)] += 1;
        }

        std::vector<int> leaves;
        for (int node = 0; node < n; ++node) {
            if (degree[static_cast<std::size_t>(node)] == 1) {
                leaves.push_back(node);
            }
        }

        int remaining = n;
        while (remaining > 2) {
            remaining -= static_cast<int>(leaves.size());
            std::vector<int> next_leaves;
            for (const int leaf : leaves) {
                for (const int neighbor : graph[static_cast<std::size_t>(leaf)]) {
                    degree[static_cast<std::size_t>(neighbor)] -= 1;
                    if (degree[static_cast<std::size_t>(neighbor)] == 1) {
                        next_leaves.push_back(neighbor);
                    }
                }
                degree[static_cast<std::size_t>(leaf)] = 0;
            }
            leaves = std::move(next_leaves);
        }

        return leaves;
    }
};
