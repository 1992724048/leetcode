#include <limits>
#include <vector>

class Solution {
public:
    auto isValidBST(TreeNode* root) -> bool {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        std::vector<TreeNode*> pending;
        TreeNode* current = root;
        long long previous_value = std::numeric_limits<long long>::lowest();

        while (current != nullptr || !pending.empty()) {
            while (current != nullptr) {
                pending.push_back(current);
                current = current->left;
            }

            current = pending.back();
            pending.pop_back();

            if (static_cast<long long>(current->val) <= previous_value) {
                return false;
            }

            previous_value = static_cast<long long>(current->val);
            current = current->right;
        }

        return true;
    }
};
