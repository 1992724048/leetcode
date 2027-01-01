#include <algorithm>

class Solution {
public:
    auto btreeGameWinningMove(TreeNode* root, int n, int x) -> bool {  // NOLINT(readability-convert-member-functions-to-static,readability-identifier-length,bugprone-easily-swappable-parameters): LeetCode template requires a non-static member function with the fixed parameter names and order
        const TreeNode* chosen = find_node(root, x);
        if (chosen == nullptr) {
            return false;
        }

        const int left_size = subtree_size(chosen->left);
        const int right_size = subtree_size(chosen->right);
        const int upper_size = n - 1 - left_size - right_size;
        const int largest_region = std::max({left_size, right_size, upper_size});

        return largest_region * 2 > n;
    }

private:
    static auto subtree_size(const TreeNode* node) -> int {
        if (node == nullptr) {
            return 0;
        }

        return 1 + subtree_size(node->left) + subtree_size(node->right);
    }

    static auto find_node(const TreeNode* node, int target) -> const TreeNode* {
        if (node == nullptr) {
            return nullptr;
        }
        if (node->val == target) {
            return node;
        }

        const TreeNode* found = find_node(node->left, target);
        return found != nullptr ? found : find_node(node->right, target);
    }
};
