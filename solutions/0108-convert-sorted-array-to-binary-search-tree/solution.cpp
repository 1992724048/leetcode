#include <cstddef>
#include <span>
#include <vector>

namespace {

auto build_balanced_tree(const std::span<const int> values) -> TreeNode* {
    if (values.empty()) {
        return nullptr;
    }

    const std::size_t middle = values.size() / 2;
    auto* root = new TreeNode{values[middle]};
    root->left = build_balanced_tree(values.first(middle));
    root->right = build_balanced_tree(values.subspan(middle + 1));

    return root;
}

}  // namespace

class Solution {
public:
    auto sortedArrayToBST(std::vector<int>& nums) -> TreeNode* {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        return build_balanced_tree(nums);
    }
};
