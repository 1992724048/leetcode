#include <utility>
#include <vector>

class Solution {
public:
    auto levelOrder(TreeNode* root) -> std::vector<std::vector<int>> {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        std::vector<std::vector<int>> levels;
        std::vector<const TreeNode*> frontier;

        if (root != nullptr) {
            frontier.push_back(root);
        }

        while (!frontier.empty()) {
            std::vector<int> values;
            values.reserve(frontier.size());
            std::vector<const TreeNode*> next_frontier;

            for (const TreeNode* node : frontier) {
                values.push_back(node->val);

                if (node->left != nullptr) {
                    next_frontier.push_back(node->left);
                }

                if (node->right != nullptr) {
                    next_frontier.push_back(node->right);
                }
            }

            levels.push_back(std::move(values));
            frontier = std::move(next_frontier);
        }

        return levels;
    }
};
