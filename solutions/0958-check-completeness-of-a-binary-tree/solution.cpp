#include <queue>

class Solution {
public:
    auto isCompleteTree(TreeNode* root) -> bool {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        std::queue<TreeNode*> pending;
        pending.push(root);
        bool seen_missing = false;

        while (!pending.empty()) {
            TreeNode* node = pending.front();
            pending.pop();
            if (node == nullptr) {
                seen_missing = true;
                continue;
            }
            if (seen_missing) {
                return false;
            }
            pending.push(node->left);
            pending.push(node->right);
        }

        return true;
    }
};
