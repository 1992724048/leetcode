#include <cstddef>
#include <queue>
#include <vector>

class Solution {
public:
    auto rightSideView(TreeNode* root) -> std::vector<int> {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        std::vector<int> right_view;
        if (root == nullptr) {
            return right_view;
        }

        std::queue<const TreeNode*> pending;
        pending.push(root);

        while (!pending.empty()) {
            const std::size_t level_size = pending.size();
            for (std::size_t order = 0; order < level_size; ++order) {
                const TreeNode* node = pending.front();
                pending.pop();

                if (node->left != nullptr) {
                    pending.push(node->left);
                }

                if (node->right != nullptr) {
                    pending.push(node->right);
                }

                if (order + 1 == level_size) {
                    right_view.push_back(node->val);
                }
            }
        }

        return right_view;
    }
};
