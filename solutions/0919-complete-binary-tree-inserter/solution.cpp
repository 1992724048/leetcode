#include <cstddef>
#include <vector>

class CBTInserter {
public:
    explicit CBTInserter(TreeNode* root) : root_(root) {
        nodes_.push_back(root);
        for (std::size_t index = 0; index < nodes_.size(); ++index) {
            TreeNode* node = nodes_[index];
            if (node->left != nullptr) {
                nodes_.push_back(node->left);
            }
            if (node->right != nullptr) {
                nodes_.push_back(node->right);
            }
        }

        while (parent_index_ < nodes_.size()) {
            const TreeNode* node = nodes_[parent_index_];
            if (node->left == nullptr || node->right == nullptr) {
                break;
            }
            ++parent_index_;
        }
    }

    auto insert(int value) -> int {
        TreeNode* parent = nodes_[parent_index_];
        auto* child = new TreeNode(value);
        if (parent->left == nullptr) {
            parent->left = child;
        } else {
            parent->right = child;
            ++parent_index_;
        }
        nodes_.push_back(child);
        return parent->val;
    }

    [[nodiscard]] auto get_root() const -> TreeNode* {
        return root_;
    }

private:
    TreeNode* root_;
    std::vector<TreeNode*> nodes_;
    std::size_t parent_index_ = 0;
};
