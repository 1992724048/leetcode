#include <vector>

class BSTIterator {
public:
    BSTIterator(TreeNode* root) {
        push_left_spine(root);
    }

    auto next() -> int {
        TreeNode* node = pending_.back();
        pending_.pop_back();
        push_left_spine(node->right);
        return node->val;
    }

    auto hasNext() -> bool {  // NOLINT(readability-make-member-function-const): LeetCode template fixes the signature
        return !pending_.empty();
    }

private:
    auto push_left_spine(TreeNode* node) -> void {
        while (node != nullptr) {
            pending_.push_back(node);
            node = node->left;
        }
    }

    std::vector<TreeNode*> pending_;
};
