#include <algorithm>
#include <utility>

class Solution {
public:
    auto rob(TreeNode* root) -> int {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        const auto [rob_root, skip_root] = best_loot(root);
        return std::max(rob_root, skip_root);
    }

private:
    static auto best_loot(TreeNode* node) -> std::pair<int, int> {
        if (node == nullptr) {
            return {0, 0};
        }

        const auto [rob_left, skip_left] = best_loot(node->left);
        const auto [rob_right, skip_right] = best_loot(node->right);
        const int rob_node = node->val + skip_left + skip_right;
        const int skip_node = std::max(rob_left, skip_left) + std::max(rob_right, skip_right);
        return {rob_node, skip_node};
    }
};
