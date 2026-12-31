class Solution {
public:
    auto searchBST(TreeNode* root, int val) -> TreeNode* {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        TreeNode* current = root;
        while (current != nullptr) {
            if (current->val == val) {
                return current;
            }

            if (val < current->val) {
                current = current->left;
            } else {
                current = current->right;
            }
        }

        return nullptr;
    }
};
