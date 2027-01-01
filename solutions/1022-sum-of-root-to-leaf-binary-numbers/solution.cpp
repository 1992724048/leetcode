#include <cstdint>
#include <tuple>
#include <vector>

class Solution {
public:
    auto sumRootToLeaf(TreeNode* root) -> int {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        std::uint32_t total = 0;
        std::vector<std::tuple<TreeNode*, std::uint32_t>> pending;
        pending.emplace_back(root, 0U);
        while (!pending.empty()) {
            const auto [node, prefix] = pending.back();
            pending.pop_back();
            const std::uint32_t path_value = (prefix << 1U) | static_cast<std::uint32_t>(node->val);
            if (node->left == nullptr && node->right == nullptr) {
                total += path_value;
                continue;
            }

            if (node->left != nullptr) {
                pending.emplace_back(node->left, path_value);
            }

            if (node->right != nullptr) {
                pending.emplace_back(node->right, path_value);
            }
        }

        return static_cast<int>(total);
    }
};
