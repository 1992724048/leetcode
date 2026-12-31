#include <algorithm>
#include <cstddef>
#include <queue>
#include <utility>

class Solution {
public:
    auto widthOfBinaryTree(TreeNode* root) -> int {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        if (root == nullptr) {
            return 0;
        }

        using Position = unsigned long long;
        std::queue<std::pair<TreeNode*, Position>> pending;
        pending.emplace(root, 0);
        int best = 1;

        while (!pending.empty()) {
            const std::size_t level_size = pending.size();
            const Position base = pending.front().second;
            Position leftmost = 0;
            Position rightmost = 0;

            for (std::size_t index = 0; index < level_size; ++index) {
                const auto [node, offset] = pending.front();
                pending.pop();
                const Position slot = offset - base;
                if (index == 0) {
                    leftmost = slot;
                }
                rightmost = slot;

                if (node->left != nullptr) {
                    pending.emplace(node->left, slot * 2);
                }
                if (node->right != nullptr) {
                    pending.emplace(node->right, (slot * 2) + 1);
                }
            }

            best = std::max(best, static_cast<int>(rightmost - leftmost + 1));
        }

        return best;
    }
};
