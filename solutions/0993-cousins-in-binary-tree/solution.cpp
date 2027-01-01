#include <queue>
#include <tuple>

class Solution {
public:
    auto isCousins(TreeNode* root, int x, int y) -> bool {  // NOLINT(readability-convert-member-functions-to-static,readability-identifier-length,bugprone-easily-swappable-parameters): LeetCode template requires a non-static member function and fixes the parameter names and order
        struct PendingNode {
            TreeNode* node;
            int parent_value;
            int depth;
        };

        std::queue<PendingNode> pending;
        pending.push(PendingNode{.node = root, .parent_value = -1, .depth = 0});

        int x_depth = -1;
        int y_depth = -1;
        int x_parent = -1;
        int y_parent = -1;

        while (!pending.empty()) {
            const PendingNode current = pending.front();
            pending.pop();

            if (current.node->val == x) {
                x_depth = current.depth;
                x_parent = current.parent_value;
            }
            if (current.node->val == y) {
                y_depth = current.depth;
                y_parent = current.parent_value;
            }

            if (current.node->left != nullptr) {
                pending.push(PendingNode{.node = current.node->left, .parent_value = current.node->val, .depth = current.depth + 1});
            }
            if (current.node->right != nullptr) {
                pending.push(PendingNode{.node = current.node->right, .parent_value = current.node->val, .depth = current.depth + 1});
            }
        }

        return x_depth == y_depth && x_parent != y_parent;
    }
};
