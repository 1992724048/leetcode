#include <algorithm>
#include <cstddef>
#include <queue>
#include <utility>
#include <vector>

class Solution {
public:
    auto levelOrderBottom(TreeNode* root) -> std::vector<std::vector<int>> {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        std::vector<std::vector<int>> levels;
        if (root == nullptr) {
            return levels;
        }

        std::queue<const TreeNode*> pending;
        pending.push(root);

        while (!pending.empty()) {
            const std::size_t level_size = pending.size();
            std::vector<int> level;
            level.reserve(level_size);

            for (std::size_t i = 0; i < level_size; ++i) {
                const TreeNode* node = pending.front();
                pending.pop();
                level.push_back(node->val);

                if (node->left != nullptr) {
                    pending.push(node->left);
                }

                if (node->right != nullptr) {
                    pending.push(node->right);
                }
            }

            levels.push_back(std::move(level));
        }

        std::ranges::reverse(levels);
        return levels;
    }
};
