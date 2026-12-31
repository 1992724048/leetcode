#include <cstddef>
#include <vector>

namespace {

void collect_paths(TreeNode* node, int remaining, std::vector<int>& current, std::vector<std::vector<int>>& paths) {
    if (node == nullptr) {
        return;
    }

    current.push_back(node->val);
    const int next_remaining = remaining - node->val;

    if (node->left == nullptr && node->right == nullptr && next_remaining == 0) {
        paths.push_back(current);
    } else {
        collect_paths(node->left, next_remaining, current, paths);
        collect_paths(node->right, next_remaining, current, paths);
    }

    current.pop_back();
}

}  // namespace

class Solution {
public:
    auto pathSum(TreeNode* root, int target_sum) -> std::vector<std::vector<int>> {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        std::vector<std::vector<int>> paths;
        std::vector<int> current;
        collect_paths(root, target_sum, current, paths);
        return paths;
    }
};
