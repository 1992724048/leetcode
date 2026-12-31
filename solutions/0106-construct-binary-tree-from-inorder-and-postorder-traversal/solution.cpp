#include <cstddef>
#include <vector>

class Solution {
public:
    auto buildTree(std::vector<int>& inorder, std::vector<int>& postorder) -> TreeNode* {  // NOLINT(readability-convert-member-functions-to-static,bugprone-easily-swappable-parameters): LeetCode template requires a non-static member function taking inorder then postorder
        const std::size_t node_count = postorder.size();
        auto* root = new TreeNode{postorder[node_count - 1]};
        std::vector<TreeNode*> pending;
        pending.push_back(root);
        std::size_t inorder_pos = node_count - 1;

        for (std::size_t i = node_count - 1; i > 0; --i) {
            TreeNode* parent = pending.back();
            const int next_value = postorder[i - 1];

            if (parent->val == inorder[inorder_pos]) {
                while (!pending.empty() && pending.back()->val == inorder[inorder_pos]) {
                    parent = pending.back();
                    pending.pop_back();
                    --inorder_pos;
                }

                parent->left = new TreeNode{next_value};
                pending.push_back(parent->left);
            } else {
                parent->right = new TreeNode{next_value};
                pending.push_back(parent->right);
            }
        }

        return root;
    }
};
