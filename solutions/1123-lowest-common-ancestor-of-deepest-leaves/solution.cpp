#include <utility>
#include <vector>

namespace {

auto deepest_subtree(TreeNode* node) -> std::pair<int, TreeNode*> {
    if (node == nullptr) {
        return {-1, nullptr};
    }

    const auto [left_depth, left_node] = deepest_subtree(node->left);
    const auto [right_depth, right_node] = deepest_subtree(node->right);
    if (left_depth > right_depth) {
        return {left_depth + 1, left_node};
    }
    if (right_depth > left_depth) {
        return {right_depth + 1, right_node};
    }
    return {left_depth + 1, node};
}

}  // namespace

class Solution {
public:
    auto lcaDeepestLeaves(TreeNode* root) -> TreeNode* {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        return deepest_subtree(root).second;
    }
};
