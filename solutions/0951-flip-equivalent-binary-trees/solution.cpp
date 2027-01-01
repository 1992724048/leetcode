class Solution {
public:
    auto flipEquiv(TreeNode* root1, TreeNode* root2) -> bool {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        return trees_match(root1, root2);
    }

private:
    static auto trees_match(TreeNode* first, TreeNode* second) -> bool {  // NOLINT(bugprone-easily-swappable-parameters): both arguments are tree roots compared symmetrically
        if (first == nullptr || second == nullptr) {
            return first == second;
        }

        if (first->val != second->val) {
            return false;
        }

        const bool same_children = trees_match(first->left, second->left) && trees_match(first->right, second->right);
        const bool swapped_children = trees_match(first->left, second->right) && trees_match(first->right, second->left);
        return same_children || swapped_children;
    }
};
