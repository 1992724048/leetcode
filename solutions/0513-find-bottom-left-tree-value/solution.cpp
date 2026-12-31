#include <cstddef>
#include <queue>

class Solution {
public:
    auto findBottomLeftValue(TreeNode* root) -> int {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        std::queue<TreeNode*> current_level;
        current_level.push(root);
        int leftmost = root->val;

        while (!current_level.empty()) {
            const std::size_t level_size = current_level.size();
            leftmost = current_level.front()->val;

            for (std::size_t index = 0; index < level_size; ++index) {
                TreeNode* node = current_level.front();
                current_level.pop();

                if (node->left != nullptr) {
                    current_level.push(node->left);
                }

                if (node->right != nullptr) {
                    current_level.push(node->right);
                }
            }
        }

        return leftmost;
    }
};
