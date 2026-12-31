#include <algorithm>

namespace {

auto measure_height(const TreeNode* node, int& diameter) -> int {
    if (node == nullptr) {
        return 0;
    }

    const int left_height = measure_height(node->left, diameter);
    const int right_height = measure_height(node->right, diameter);
    diameter = std::max(diameter, left_height + right_height);

    return std::max(left_height, right_height) + 1;
}

}  // namespace

class Solution {
public:
    auto diameterOfBinaryTree(TreeNode* root) -> int {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        int diameter = 0;
        measure_height(root, diameter);

        return diameter;
    }
};
