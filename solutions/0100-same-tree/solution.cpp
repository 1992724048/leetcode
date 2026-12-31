class Solution {
public:
    auto isSameTree(TreeNode* first, TreeNode* second) -> bool {  // NOLINT(readability-convert-member-functions-to-static,bugprone-easily-swappable-parameters): LeetCode template requires a non-static member function with two node parameters in this order
        if (first == nullptr || second == nullptr) {
            return first == second;
        }

        if (first->val != second->val) {
            return false;
        }

        return isSameTree(first->left, second->left) && isSameTree(first->right, second->right);
    }
};
