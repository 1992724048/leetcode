#include <vector>

class Solution {
public:
    auto kthSmallest(TreeNode* root, int k) -> int {  // NOLINT(readability-convert-member-functions-to-static, readability-identifier-length): LeetCode template fixes the non-static member signature and parameter name
        std::vector<TreeNode*> pending;
        TreeNode* current = root;
        int visited = 0;

        while (current != nullptr || !pending.empty()) {
            while (current != nullptr) {
                pending.push_back(current);
                current = current->left;
            }

            current = pending.back();
            pending.pop_back();
            ++visited;
            if (visited == k) {
                return current->val;
            }

            current = current->right;
        }

        return -1;
    }
};
