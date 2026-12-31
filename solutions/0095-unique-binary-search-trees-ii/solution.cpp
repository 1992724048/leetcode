#include <vector>

namespace {

auto build_trees(const int low, const int high) -> std::vector<TreeNode*> {  // NOLINT(bugprone-easily-swappable-parameters): range bounds are ordered (low <= high) and not interchangeable
    std::vector<TreeNode*> trees;
    if (low > high) {
        trees.push_back(nullptr);
        return trees;
    }

    for (int root_value = low; root_value <= high; ++root_value) {
        const std::vector<TreeNode*> left_trees = build_trees(low, root_value - 1);
        const std::vector<TreeNode*> right_trees = build_trees(root_value + 1, high);

        for (TreeNode* left_child : left_trees) {
            for (TreeNode* right_child : right_trees) {
                trees.push_back(new TreeNode{root_value, left_child, right_child});
            }
        }
    }

    return trees;
}

}  // namespace

class Solution {
public:
    auto generateTrees(int n) -> std::vector<TreeNode*> {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        return build_trees(1, n);
    }
};
