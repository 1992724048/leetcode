#include <cstddef>
#include <vector>

class Solution {
public:
    auto allPathsSourceTarget(std::vector<std::vector<int>>& graph) -> std::vector<std::vector<int>> {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        const int node_count = static_cast<int>(graph.size());
        std::vector<std::vector<int>> paths;
        std::vector<int> current_path{0};

        collect_paths(graph, 0, node_count - 1, current_path, paths);
        return paths;
    }

private:
    static auto collect_paths(const std::vector<std::vector<int>>& graph, const int node, const int target, std::vector<int>& path, std::vector<std::vector<int>>& paths) -> void {
        if (node == target) {
            paths.push_back(path);
            return;
        }

        for (const int next_node : graph[static_cast<std::size_t>(node)]) {
            path.push_back(next_node);
            collect_paths(graph, next_node, target, path, paths);
            path.pop_back();
        }
    }
};
