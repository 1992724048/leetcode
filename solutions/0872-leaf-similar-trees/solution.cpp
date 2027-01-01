#include <vector>

namespace {

auto collect_leaves(const TreeNode* node, std::vector<int>& leaves) -> void {
    if (node == nullptr) {
        return;
    }

    if (node->left == nullptr && node->right == nullptr) {
        leaves.push_back(node->val);
        return;
    }

    collect_leaves(node->left, leaves);
    collect_leaves(node->right, leaves);
}

}  // namespace

class Solution {
public:
    auto leafSimilar(TreeNode* root1, TreeNode* root2) -> bool {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        std::vector<int> first_leaves;
        std::vector<int> second_leaves;
        collect_leaves(root1, first_leaves);
        collect_leaves(root2, second_leaves);
        return first_leaves == second_leaves;
    }
};
