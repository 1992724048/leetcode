namespace {

auto leftmost_depth(const TreeNode* node) -> int {
    int depth = 0;
    while (node != nullptr) {
        ++depth;
        node = node->left;
    }

    return depth;
}

auto rightmost_depth(const TreeNode* node) -> int {
    int depth = 0;
    while (node != nullptr) {
        ++depth;
        node = node->right;
    }

    return depth;
}

auto count_complete_nodes(const TreeNode* root) -> int {
    if (root == nullptr) {
        return 0;
    }

    const int left_depth = leftmost_depth(root);
    const int right_depth = rightmost_depth(root);
    if (left_depth == right_depth) {
        return (1 << left_depth) - 1;
    }

    return 1 + count_complete_nodes(root->left) + count_complete_nodes(root->right);
}

}  // namespace

class Solution {
public:
    auto countNodes(TreeNode* root) -> int {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        return count_complete_nodes(root);
    }
};
