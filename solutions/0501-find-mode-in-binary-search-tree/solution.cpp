#include <optional>
#include <vector>

class Solution {
public:
    auto findMode(TreeNode* root) -> std::vector<int> {
        traverse(root);
        return modes_;
    }

private:
    auto traverse(TreeNode* node) -> void {
        if (node == nullptr) {
            return;
        }

        traverse(node->left);
        visit(node->val);
        traverse(node->right);
    }

    auto visit(const int value) -> void {
        if (current_value_ == value) {
            ++current_count_;
        } else {
            current_value_ = value;
            current_count_ = 1;
        }

        if (current_count_ > max_count_) {
            max_count_ = current_count_;
            modes_.clear();
            modes_.push_back(value);
        } else if (current_count_ == max_count_) {
            modes_.push_back(value);
        }
    }

    int current_count_ = 0;
    int max_count_ = 0;
    std::optional<int> current_value_;
    std::vector<int> modes_;
};
