#include <cstddef>
#include <vector>

class Solution {
public:
    auto buildTree(std::vector<int>& preorder, std::vector<int>& inorder) -> TreeNode* {  // NOLINT(readability-convert-member-functions-to-static,bugprone-easily-swappable-parameters): LeetCode template requires a non-static member function taking preorder then inorder
        auto* root = new TreeNode{preorder[0]};
        std::vector<TreeNode*> pending;
        pending.push_back(root);
        std::size_t inorder_pos = 0;

        for (std::size_t i = 1; i < preorder.size(); ++i) {
            TreeNode* parent = pending.back();

            if (parent->val == inorder[inorder_pos]) {
                while (!pending.empty() && pending.back()->val == inorder[inorder_pos]) {
                    parent = pending.back();
                    pending.pop_back();
                    ++inorder_pos;
                }

                parent->right = new TreeNode{preorder[i]};
                pending.push_back(parent->right);
            } else {
                parent->left = new TreeNode{preorder[i]};
                pending.push_back(parent->left);
            }
        }

        return root;
    }
};
