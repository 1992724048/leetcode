class Solution {
public:
    auto lowestCommonAncestor(TreeNode* root, TreeNode* p, TreeNode* q) -> TreeNode* {  // NOLINT(readability-convert-member-functions-to-static, bugprone-easily-swappable-parameters, readability-identifier-length): LeetCode template fixes the non-static member signature and parameter names
        if (root == nullptr || root == p || root == q) {
            return root;
        }

        TreeNode* left_result = lowestCommonAncestor(root->left, p, q);
        TreeNode* right_result = lowestCommonAncestor(root->right, p, q);

        if (left_result != nullptr && right_result != nullptr) {
            return root;
        }

        if (left_result != nullptr) {
            return left_result;
        }

        return right_result;
    }
};
