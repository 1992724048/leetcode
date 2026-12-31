#include <cstdlib>

namespace {

auto accumulate_tilt(const TreeNode* node, int& tilt_sum) -> int {
    if (node == nullptr) {
        return 0;
    }

    const int left_sum = accumulate_tilt(node->left, tilt_sum);
    const int right_sum = accumulate_tilt(node->right, tilt_sum);
    tilt_sum += std::abs(left_sum - right_sum);

    return left_sum + right_sum + node->val;
}

}  // namespace

class Solution {
public:
    auto findTilt(TreeNode* root) -> int {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        int tilt_sum = 0;
        accumulate_tilt(root, tilt_sum);

        return tilt_sum;
    }
};
