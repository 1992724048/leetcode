#include <cstddef>
#include <queue>

class Solution {
public:
    auto minDepth(TreeNode* root) -> int {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        if (root == nullptr) {
            return 0;
        }

        std::queue<const TreeNode*> pending;
        pending.push(root);
        int depth = 0;

        while (!pending.empty()) {
            ++depth;
            const std::size_t level_size = pending.size();

            for (std::size_t i = 0; i < level_size; ++i) {
                const TreeNode* node = pending.front();
                pending.pop();

                if (node->left == nullptr && node->right == nullptr) {
                    return depth;
                }

                if (node->left != nullptr) {
                    pending.push(node->left);
                }

                if (node->right != nullptr) {
                    pending.push(node->right);
                }
            }
        }

        return depth;
    }
};
