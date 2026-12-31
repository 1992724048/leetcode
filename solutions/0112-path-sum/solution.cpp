class Solution {
public:
    auto hasPathSum(TreeNode* root, int targetSum) -> bool {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        if (root == nullptr) {
            return false;
        }

        if (root->left == nullptr && root->right == nullptr) {
            return root->val == targetSum;
        }

        const int remaining_sum = targetSum - root->val;
        return hasPathSum(root->left, remaining_sum) || hasPathSum(root->right, remaining_sum);
    }
};
