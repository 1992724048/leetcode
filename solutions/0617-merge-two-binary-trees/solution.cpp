class Solution {
public:
    auto mergeTrees(TreeNode* root1, TreeNode* root2) -> TreeNode* {  // NOLINT(readability-convert-member-functions-to-static,bugprone-easily-swappable-parameters): LeetCode template requires a non-static member function with two tree parameters
        if (root1 == nullptr) {
            return root2;
        }

        if (root2 == nullptr) {
            return root1;
        }

        root1->val += root2->val;
        root1->left = mergeTrees(root1->left, root2->left);
        root1->right = mergeTrees(root1->right, root2->right);

        return root1;
    }
};
