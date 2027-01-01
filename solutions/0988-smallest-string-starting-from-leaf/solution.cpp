#include <string>
#include <utility>
#include <vector>

class Solution {
public:
    auto smallestFromLeaf(TreeNode* root) -> std::string {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        std::vector<std::pair<TreeNode*, bool>> pending;
        pending.emplace_back(root, false);

        std::string path;
        std::string best;

        while (!pending.empty()) {
            const auto [node, leaving] = pending.back();
            pending.pop_back();

            if (leaving) {
                path.pop_back();
                continue;
            }

            path.push_back(static_cast<char>('a' + node->val));
            pending.emplace_back(node, true);

            if (node->left == nullptr && node->right == nullptr) {
                std::string candidate(path.rbegin(), path.rend());
                if (best.empty() || candidate < best) {
                    best = std::move(candidate);
                }
                continue;
            }

            if (node->right != nullptr) {
                pending.emplace_back(node->right, false);
            }
            if (node->left != nullptr) {
                pending.emplace_back(node->left, false);
            }
        }

        return best;
    }
};
