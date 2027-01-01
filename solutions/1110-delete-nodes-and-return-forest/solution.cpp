#include <cstddef>
#include <vector>

namespace {

constexpr int max_node_value = 1000;
constexpr std::size_t node_value_table_size = static_cast<std::size_t>(max_node_value) + 1;

auto remove_deleted_nodes(TreeNode* node, bool parent_removed, const std::vector<bool>& deleted, std::vector<TreeNode*>& forest) -> TreeNode* {
    if (node == nullptr) {
        return nullptr;
    }

    const bool removed = deleted[static_cast<std::size_t>(node->val)];
    if (!removed && parent_removed) {
        forest.push_back(node);
    }

    node->left = remove_deleted_nodes(node->left, removed, deleted, forest);
    node->right = remove_deleted_nodes(node->right, removed, deleted, forest);
    return removed ? nullptr : node;
}

}  // namespace

class Solution {
public:
    auto delNodes(TreeNode* root, std::vector<int>& to_delete) -> std::vector<TreeNode*> {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        std::vector<bool> deleted(node_value_table_size, false);
        for (const int value : to_delete) {
            deleted[static_cast<std::size_t>(value)] = true;
        }

        std::vector<TreeNode*> forest;
        remove_deleted_nodes(root, true, deleted, forest);
        return forest;
    }
};
