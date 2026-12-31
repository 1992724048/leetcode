namespace {

auto is_same_tree(const TreeNode* first, const TreeNode* second) -> bool {  // NOLINT(bugprone-easily-swappable-parameters): both parameters are tree nodes compared symmetrically
    if (first == nullptr || second == nullptr) {
        return first == second;
    }
    if (first->val != second->val) {
        return false;
    }

    return is_same_tree(first->left, second->left) && is_same_tree(first->right, second->right);
}

}  // namespace

class Solution {
public:
    auto isSubtree(TreeNode* root, TreeNode* sub_root) -> bool {  // NOLINT(readability-convert-member-functions-to-static,bugprone-easily-swappable-parameters): LeetCode template requires a non-static member function and two tree node parameters
        if (root == nullptr) {
            return false;
        }
        if (is_same_tree(root, sub_root)) {
            return true;
        }

        return isSubtree(root->left, sub_root) || isSubtree(root->right, sub_root);
    }
};
