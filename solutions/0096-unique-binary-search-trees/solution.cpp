#include <cstddef>
#include <vector>

class Solution {
public:
    auto numTrees(int node_count) -> int {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        const auto total = static_cast<std::size_t>(node_count);
        std::vector<int> tree_counts(total + 1, 0);
        tree_counts.at(0) = 1;

        for (std::size_t nodes = 1; nodes <= total; ++nodes) {
            int current_count = 0;
            for (std::size_t left_nodes = 0; left_nodes < nodes; ++left_nodes) {
                const std::size_t right_nodes = nodes - 1 - left_nodes;
                current_count += tree_counts.at(left_nodes) * tree_counts.at(right_nodes);
            }
            tree_counts.at(nodes) = current_count;
        }

        return tree_counts.at(total);
    }
};
