#include <cstddef>
#include <utility>
#include <vector>

/**
 * Definition for a binary tree node.
 * struct TreeNode {
 *     int val;
 *     TreeNode *left;
 *     TreeNode *right;
 *     TreeNode() : val(0), left(nullptr), right(nullptr) {}
 *     TreeNode(int x) : val(x), left(nullptr), right(nullptr) {}
 *     TreeNode(int x, TreeNode *left, TreeNode *right) : val(x), left(left), right(right) {}
 * };
 */
class Solution {
public:
    auto flipMatchVoyage(TreeNode* root, std::vector<int>& voyage) -> std::vector<int> {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        std::size_t position = 0;
        std::vector<int> flipped;

        auto walk = [&](auto&& self, TreeNode* node) -> bool {
            if (node == nullptr) {
                return true;
            }

            if (position >= voyage.size() || node->val != voyage[position]) {
                return false;
            }
            ++position;

            if (node->left != nullptr && (position >= voyage.size() || node->left->val != voyage[position])) {
                flipped.push_back(node->val);
                std::swap(node->left, node->right);
            }

            return self(self, node->left) && self(self, node->right);
        };

        if (!walk(walk, root)) {
            return {-1};
        }

        return flipped;
    }
};
