#include <utility>

namespace {

auto invert_subtree(TreeNode* node) -> void {
    if (node == nullptr) {
        return;
    }

    std::swap(node->left, node->right);
    invert_subtree(node->left);
    invert_subtree(node->right);
}

}  // namespace

class Solution {
public:
    auto invertTree(TreeNode* root) -> TreeNode* {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        invert_subtree(root);
        return root;
    }
};
