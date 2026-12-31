#include <algorithm>
#include <vector>

class Solution {
public:
    auto postorderTraversal(TreeNode* root) -> std::vector<int> {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        std::vector<int> values;
        std::vector<const TreeNode*> stack;
        if (root != nullptr) {
            stack.push_back(root);
        }

        while (!stack.empty()) {
            const TreeNode* node = stack.back();
            stack.pop_back();
            values.push_back(node->val);

            if (node->left != nullptr) {
                stack.push_back(node->left);
            }
            if (node->right != nullptr) {
                stack.push_back(node->right);
            }
        }

        std::ranges::reverse(values);
        return values;
    }
};
