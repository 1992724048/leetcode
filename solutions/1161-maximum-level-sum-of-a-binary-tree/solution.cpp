#include <cstddef>
#include <limits>
#include <queue>

class Solution {
public:
    auto maxLevelSum(TreeNode* root) -> int {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        std::queue<const TreeNode*> frontier;
        frontier.push(root);
        int best_level = 0;
        int best_sum = std::numeric_limits<int>::min();
        int level = 0;

        while (!frontier.empty()) {
            ++level;
            const std::size_t level_size = frontier.size();
            int level_sum = 0;
            for (std::size_t visited = 0; visited < level_size; ++visited) {
                const TreeNode* node = frontier.front();
                frontier.pop();
                level_sum += node->val;
                if (node->left != nullptr) {
                    frontier.push(node->left);
                }
                if (node->right != nullptr) {
                    frontier.push(node->right);
                }
            }

            if (level_sum > best_sum) {
                best_sum = level_sum;
                best_level = level;
            }
        }

        return best_level;
    }
};
