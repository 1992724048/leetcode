#include <cstddef>
#include <vector>

namespace {

constexpr std::size_t kStackCapacity = 128;

}  // namespace

class Solution {
public:
    auto increasingBST(TreeNode* root) -> TreeNode* {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        TreeNode anchor;
        TreeNode* tail = &anchor;
        std::vector<TreeNode*> pending;
        pending.reserve(kStackCapacity);
        TreeNode* current = root;

        while (current != nullptr || !pending.empty()) {
            while (current != nullptr) {
                pending.push_back(current);
                current = current->left;
            }

            current = pending.back();
            pending.pop_back();

            TreeNode* right_subtree = current->right;
            current->left = nullptr;
            tail->right = current;
            tail = current;
            current = right_subtree;
        }

        return anchor.right;
    }
};
