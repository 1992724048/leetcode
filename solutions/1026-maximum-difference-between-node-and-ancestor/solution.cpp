#include <algorithm>
#include <tuple>
#include <vector>

class Solution {
public:
    auto maxAncestorDiff(TreeNode* root) -> int {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        int best = 0;
        std::vector<std::tuple<TreeNode*, int, int>> pending;
        pending.emplace_back(root, root->val, root->val);
        while (!pending.empty()) {
            const auto [node, low, high] = pending.back();
            pending.pop_back();
            best = std::max(best, high - low);

            if (node->left != nullptr) {
                pending.emplace_back(node->left, std::min(low, node->left->val), std::max(high, node->left->val));
            }

            if (node->right != nullptr) {
                pending.emplace_back(node->right, std::min(low, node->right->val), std::max(high, node->right->val));
            }
        }

        return best;
    }
};
