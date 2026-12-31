#include <cstddef>
#include <queue>
#include <vector>

class Solution {
public:
    auto averageOfLevels(TreeNode* root) -> std::vector<double> {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        std::vector<double> averages;
        std::queue<TreeNode*> level;
        level.push(root);

        while (!level.empty()) {
            const std::size_t level_size = level.size();
            long long level_sum = 0;
            for (std::size_t i = 0; i < level_size; ++i) {
                TreeNode* node = level.front();
                level.pop();
                level_sum += node->val;
                if (node->left != nullptr) {
                    level.push(node->left);
                }
                if (node->right != nullptr) {
                    level.push(node->right);
                }
            }

            averages.push_back(static_cast<double>(level_sum) / static_cast<double>(level_size));
        }

        return averages;
    }
};
