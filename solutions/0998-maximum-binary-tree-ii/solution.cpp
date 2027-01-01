class Solution {
public:
    auto insertIntoMaxTree(TreeNode* root, int val) -> TreeNode* {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        if (root->val < val) {
            return new TreeNode(val, root, nullptr);
        }

        TreeNode* current = root;
        while (current->right != nullptr && current->right->val > val) {
            current = current->right;
        }

        auto* inserted = new TreeNode(val, current->right, nullptr);
        current->right = inserted;
        return root;
    }
};
