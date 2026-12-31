#include <algorithm>
#include <limits>

namespace {
auto collect_gain(const TreeNode* node, int& best_sum) -> int {
    if (node == nullptr) {
        return 0;
    }

    const int left_gain = std::max(0, collect_gain(node->left, best_sum));
    const int right_gain = std::max(0, collect_gain(node->right, best_sum));
    best_sum = std::max(best_sum, node->val + left_gain + right_gain);

    return node->val + std::max(left_gain, right_gain);
}
}  // namespace

class Solution {
public:
    auto maxPathSum(TreeNode* root) -> int {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        int best_sum = std::numeric_limits<int>::lowest();
        collect_gain(root, best_sum);

        return best_sum;
    }
};
