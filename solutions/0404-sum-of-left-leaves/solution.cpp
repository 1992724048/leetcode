namespace {

auto is_leaf(const TreeNode* node) -> bool {
    return node->left == nullptr && node->right == nullptr;
}

auto sum_left_subtree(const TreeNode* node, bool is_left_child) -> int {
    if (node == nullptr) {
        return 0;
    }

    if (is_left_child && is_leaf(node)) {
        return node->val;
    }

    return sum_left_subtree(node->left, true) + sum_left_subtree(node->right, false);
}

}  // namespace

class Solution {
public:
    auto sumOfLeftLeaves(TreeNode* root) -> int {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template fixes the non-static member signature
        return sum_left_subtree(root, false);
    }
};
