#include <utility>
#include <vector>

class Solution {
public:
    auto maxDepth(TreeNode* root) -> int {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        if (root == nullptr) {
            return 0;
        }

        int depth = 0;
        std::vector<const TreeNode*> frontier{root};

        while (!frontier.empty()) {
            std::vector<const TreeNode*> next_frontier;

            for (const TreeNode* node : frontier) {
                if (node->left != nullptr) {
                    next_frontier.push_back(node->left);
                }

                if (node->right != nullptr) {
                    next_frontier.push_back(node->right);
                }
            }

            frontier = std::move(next_frontier);
            ++depth;
        }

        return depth;
    }
};
