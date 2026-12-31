#include <utility>
#include <vector>

class Solution {
public:
    auto isSymmetric(TreeNode* root) -> bool {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        if (root == nullptr) {
            return true;
        }

        std::vector<std::pair<const TreeNode*, const TreeNode*>> pending;
        pending.emplace_back(root->left, root->right);

        while (!pending.empty()) {
            const auto [left_node, right_node] = pending.back();
            pending.pop_back();

            if (left_node == nullptr || right_node == nullptr) {
                if (left_node != right_node) {
                    return false;
                }
                continue;
            }

            if (left_node->val != right_node->val) {
                return false;
            }

            pending.emplace_back(left_node->left, right_node->right);
            pending.emplace_back(left_node->right, right_node->left);
        }

        return true;
    }
};
