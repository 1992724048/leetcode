class Solution {
public:
    auto rangeSumBST(TreeNode* root, int low, int high) -> int {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        if (root == nullptr) {
            return 0;
        }

        if (root->val < low) {
            return rangeSumBST(root->right, low, high);
        }

        if (root->val > high) {
            return rangeSumBST(root->left, low, high);
        }

        return root->val + rangeSumBST(root->left, low, high) + rangeSumBST(root->right, low, high);
    }
};
