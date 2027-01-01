#include <cstdlib>

/**
 * Definition for a binary tree node.
 * struct TreeNode {
 *     int val;
 *     TreeNode *left;
 *     TreeNode *right;
 *     TreeNode() : val(0), left(nullptr), right(nullptr) {}
 *     TreeNode(int x) : val(x), left(nullptr), right(nullptr) {}
 *     TreeNode(int x, TreeNode *left, TreeNode *right) : val(x), left(left), right(right) {}
 * };
 */
class Solution {
public:
    auto distributeCoins(TreeNode* root) -> int {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        int moves = 0;

        auto dfs = [&](auto&& self, TreeNode* node) -> int {
            if (node == nullptr) {
                return 0;
            }

            const int left_excess = self(self, node->left);
            const int right_excess = self(self, node->right);
            moves += std::abs(left_excess) + std::abs(right_excess);

            return node->val + left_excess + right_excess - 1;
        };

        static_cast<void>(dfs(dfs, root));
        return moves;
    }
};
