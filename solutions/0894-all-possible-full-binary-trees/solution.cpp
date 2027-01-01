#include <cstddef>
#include <vector>

class Solution {
public:
    auto allPossibleFBT(int node_count) -> std::vector<TreeNode*> {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template fixes the non-static member signature
        if (node_count % 2 == 0) {
            return {};
        }

        std::vector<std::vector<TreeNode*>> full_trees(static_cast<std::size_t>(node_count) + 1);
        full_trees[1].push_back(new TreeNode(0));

        for (int current = 3; current <= node_count; current += 2) {
            for (int left_nodes = 1; left_nodes < current; left_nodes += 2) {
                const int right_nodes = current - 1 - left_nodes;
                for (TreeNode* left_tree : full_trees[static_cast<std::size_t>(left_nodes)]) {
                    for (TreeNode* right_tree : full_trees[static_cast<std::size_t>(right_nodes)]) {
                        full_trees[static_cast<std::size_t>(current)].push_back(new TreeNode(0, left_tree, right_tree));
                    }
                }
            }
        }

        return full_trees[static_cast<std::size_t>(node_count)];
    }
};
