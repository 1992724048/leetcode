#include <algorithm>
#include <cstddef>
#include <limits>
#include <queue>
#include <vector>

class Solution {
public:
    auto largestValues(TreeNode* root) -> std::vector<int> {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        std::vector<int> row_maximums;
        if (root == nullptr) {
            return row_maximums;
        }

        std::queue<TreeNode*> current_level;
        current_level.push(root);
        while (!current_level.empty()) {
            const std::size_t level_size = current_level.size();
            int row_maximum = std::numeric_limits<int>::lowest();

            for (std::size_t index = 0; index < level_size; ++index) {
                TreeNode* node = current_level.front();
                current_level.pop();
                row_maximum = std::max(row_maximum, node->val);

                if (node->left != nullptr) {
                    current_level.push(node->left);
                }

                if (node->right != nullptr) {
                    current_level.push(node->right);
                }
            }

            row_maximums.push_back(row_maximum);
        }

        return row_maximums;
    }
};
