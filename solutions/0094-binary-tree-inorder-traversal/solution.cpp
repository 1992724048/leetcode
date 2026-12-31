#include <vector>

class Solution {
public:
    auto inorderTraversal(TreeNode* root) -> std::vector<int> {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        std::vector<int> values;
        std::vector<const TreeNode*> stack;
        const TreeNode* current = root;

        while (current != nullptr || !stack.empty()) {
            while (current != nullptr) {
                stack.push_back(current);
                current = current->left;
            }

            current = stack.back();
            stack.pop_back();
            values.push_back(current->val);

            current = current->right;
        }

        return values;
    }
};
