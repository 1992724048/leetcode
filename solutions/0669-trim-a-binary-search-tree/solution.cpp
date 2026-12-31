class Solution {
public:
    auto trimBST(TreeNode* root, int low, int high) -> TreeNode* {  // NOLINT(readability-convert-member-functions-to-static, bugprone-easily-swappable-parameters): LeetCode template fixes the non-static signature and ordered bounds
        if (root == nullptr) {
            return nullptr;
        }

        if (root->val < low) {
            return trimBST(root->right, low, high);
        }

        if (root->val > high) {
            return trimBST(root->left, low, high);
        }

        root->left = trimBST(root->left, low, high);
        root->right = trimBST(root->right, low, high);

        return root;
    }
};
