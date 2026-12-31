#include <utility>
#include <vector>

class Solution {
public:
    void recoverTree(TreeNode* root) {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        std::vector<TreeNode*> pending;
        TreeNode* current = root;
        TreeNode* previous = nullptr;
        TreeNode* first_wrong = nullptr;
        TreeNode* second_wrong = nullptr;

        while (current != nullptr || !pending.empty()) {
            while (current != nullptr) {
                pending.push_back(current);
                current = current->left;
            }

            current = pending.back();
            pending.pop_back();

            if (previous != nullptr && previous->val > current->val) {
                if (first_wrong == nullptr) {
                    first_wrong = previous;
                }
                second_wrong = current;
            }

            previous = current;
            current = current->right;
        }

        if (first_wrong != nullptr && second_wrong != nullptr) {
            std::swap(first_wrong->val, second_wrong->val);
        }
    }
};
