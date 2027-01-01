#include <cstddef>
#include <vector>

class Solution {
public:
    auto bstToGst(TreeNode* root) -> TreeNode* {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        int running_sum = 0;
        std::vector<TreeNode*> pending;
        TreeNode* current = root;
        while (current != nullptr || !pending.empty()) {
            while (current != nullptr) {
                pending.push_back(current);
                current = current->right;
            }

            current = pending.back();
            pending.pop_back();
            running_sum += current->val;
            current->val = running_sum;
            current = current->left;
        }

        return root;
    }
};
