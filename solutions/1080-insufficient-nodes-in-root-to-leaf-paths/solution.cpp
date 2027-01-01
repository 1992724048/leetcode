#include <cstdint>

class Solution {
public:
    auto sufficientSubset(TreeNode* root, int limit) -> TreeNode* {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        return prune(root, static_cast<std::int64_t>(limit));
    }

private:
    static auto prune(TreeNode* node, std::int64_t remaining_limit) -> TreeNode* {
        if (node == nullptr) {
            return nullptr;
        }

        if (node->left == nullptr && node->right == nullptr) {
            if (node->val >= remaining_limit) {
                return node;
            }
            return nullptr;
        }

        node->left = prune(node->left, remaining_limit - node->val);
        node->right = prune(node->right, remaining_limit - node->val);
        if (node->left == nullptr && node->right == nullptr) {
            return nullptr;
        }

        return node;
    }
};
