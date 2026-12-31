#include <cstddef>
#include <queue>

class Solution {
public:
    auto addOneRow(TreeNode* root, int val, int depth) -> TreeNode* {  // NOLINT(readability-convert-member-functions-to-static, bugprone-easily-swappable-parameters): LeetCode template requires a non-static member function with these parameter types
        if (depth == 1) {
            return new TreeNode(val, root, nullptr);
        }

        std::queue<TreeNode*> level;
        level.push(root);
        for (int current_depth = 1; current_depth < depth - 1; ++current_depth) {
            const std::size_t level_size = level.size();
            for (std::size_t i = 0; i < level_size; ++i) {
                TreeNode* node = level.front();
                level.pop();
                if (node->left != nullptr) {
                    level.push(node->left);
                }
                if (node->right != nullptr) {
                    level.push(node->right);
                }
            }
        }

        while (!level.empty()) {
            TreeNode* node = level.front();
            level.pop();

            node->left = new TreeNode(val, node->left, nullptr);
            node->right = new TreeNode(val, nullptr, node->right);
        }

        return root;
    }
};
