#include <queue>

class Solution {
public:
    auto isUnivalTree(TreeNode* root) -> bool {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        const int common_value = root->val;
        std::queue<TreeNode*> pending;
        pending.push(root);

        while (!pending.empty()) {
            TreeNode* node = pending.front();
            pending.pop();
            if (node->val != common_value) {
                return false;
            }
            if (node->left != nullptr) {
                pending.push(node->left);
            }
            if (node->right != nullptr) {
                pending.push(node->right);
            }
        }

        return true;
    }
};
