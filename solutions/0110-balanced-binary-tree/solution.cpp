#include <algorithm>
#include <cstdlib>

namespace {

auto measure_height(const TreeNode* node) -> int {
    if (node == nullptr) {
        return 0;
    }

    const int left_height = measure_height(node->left);
    if (left_height < 0) {
        return -1;
    }

    const int right_height = measure_height(node->right);
    if (right_height < 0) {
        return -1;
    }

    if (std::abs(left_height - right_height) > 1) {
        return -1;
    }

    return std::max(left_height, right_height) + 1;
}

}  // namespace

class Solution {
public:
    auto isBalanced(TreeNode* root) -> bool {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        return measure_height(root) >= 0;
    }
};
