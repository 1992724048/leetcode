#include <vector>

class Solution {
public:
    auto convertBST(TreeNode* root) -> TreeNode* {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        int running_sum = 0;
        std::vector<TreeNode*> stack;
        TreeNode* current = root;

        while (current != nullptr || !stack.empty()) {
            while (current != nullptr) {
                stack.push_back(current);
                current = current->right;
            }

            current = stack.back();
            stack.pop_back();
            running_sum += current->val;
            current->val = running_sum;
            current = current->left;
        }

        return root;
    }
};
