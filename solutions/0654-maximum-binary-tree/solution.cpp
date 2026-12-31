#include <algorithm>
#include <cstddef>
#include <vector>

namespace {

auto build_max_tree(const std::vector<int>& nums, const std::size_t begin, const std::size_t end) -> TreeNode* {  // NOLINT(bugprone-easily-swappable-parameters): begin and end are ordered range bounds
    if (begin >= end) {
        return nullptr;
    }

    const auto max_position = std::max_element(nums.begin() + static_cast<std::ptrdiff_t>(begin), nums.begin() + static_cast<std::ptrdiff_t>(end));
    const std::size_t max_index = static_cast<std::size_t>(max_position - nums.begin());
    auto* node = new TreeNode{nums[max_index]};
    node->left = build_max_tree(nums, begin, max_index);
    node->right = build_max_tree(nums, max_index + 1, end);

    return node;
}

}  // namespace

class Solution {
public:
    auto constructMaximumBinaryTree(std::vector<int>& nums) -> TreeNode* {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        return build_max_tree(nums, 0, nums.size());
    }
};
