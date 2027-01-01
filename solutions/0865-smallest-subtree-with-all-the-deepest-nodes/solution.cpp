#include <utility>

class Solution {
public:
    auto subtreeWithAllDeepest(TreeNode* root) -> TreeNode* {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        return deepest(root).first;
    }

private:
    static auto deepest(TreeNode* node) -> std::pair<TreeNode*, int> {
        if (node == nullptr) {
            return {nullptr, -1};
        }

        const std::pair<TreeNode*, int> left = deepest(node->left);
        const std::pair<TreeNode*, int> right = deepest(node->right);
        if (left.second == right.second) {
            return {node, left.second + 1};
        }
        if (left.second > right.second) {
            return {left.first, left.second + 1};
        }

        return {right.first, right.second + 1};
    }
};
