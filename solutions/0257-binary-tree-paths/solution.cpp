#include <cstddef>
#include <string>
#include <vector>

namespace {

auto collect_paths(const TreeNode* node, std::string& current, std::vector<std::string>& paths) -> void {
    const std::size_t original_size = current.size();
    if (!current.empty()) {
        current += "->";
    }

    current += std::to_string(node->val);

    if (node->left == nullptr && node->right == nullptr) {
        paths.push_back(current);
    } else {
        if (node->left != nullptr) {
            collect_paths(node->left, current, paths);
        }

        if (node->right != nullptr) {
            collect_paths(node->right, current, paths);
        }
    }

    current.resize(original_size);
}

}  // namespace

class Solution {
public:
    auto binaryTreePaths(TreeNode* root) -> std::vector<std::string> {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template fixes the non-static member signature
        std::vector<std::string> paths;
        if (root == nullptr) {
            return paths;
        }

        std::string current;
        collect_paths(root, current, paths);
        return paths;
    }
};
