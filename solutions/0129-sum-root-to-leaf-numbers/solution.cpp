#include <cstdint>

namespace {

auto accumulate_paths(TreeNode* node, std::int64_t prefix) -> std::int64_t {
    const std::int64_t current = (prefix * 10) + node->val;
    if (node->left == nullptr && node->right == nullptr) {
        return current;
    }

    std::int64_t total = 0;
    if (node->left != nullptr) {
        total += accumulate_paths(node->left, current);
    }
    if (node->right != nullptr) {
        total += accumulate_paths(node->right, current);
    }

    return total;
}

}  // namespace

class Solution {
public:
    auto sumNumbers(TreeNode* root) -> int {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        if (root == nullptr) {
            return 0;
        }

        return static_cast<int>(accumulate_paths(root, 0));
    }
};
