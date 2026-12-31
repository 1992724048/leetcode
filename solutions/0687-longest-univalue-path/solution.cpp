#include <algorithm>

namespace {

auto downward_length(const TreeNode* node, int& longest) -> int {
    if (node == nullptr) {
        return 0;
    }

    const int left_child = downward_length(node->left, longest);
    const int right_child = downward_length(node->right, longest);
    const int left_length = node->left != nullptr && node->left->val == node->val ? left_child + 1 : 0;
    const int right_length = node->right != nullptr && node->right->val == node->val ? right_child + 1 : 0;

    longest = std::max(longest, left_length + right_length);
    return std::max(left_length, right_length);
}

}  // namespace

class Solution {
public:
    auto longestUnivaluePath(TreeNode* root) -> int {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        int longest = 0;
        downward_length(root, longest);
        return longest;
    }
};
