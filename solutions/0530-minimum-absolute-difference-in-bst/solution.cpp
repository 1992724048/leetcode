#include <algorithm>
#include <limits>

namespace {

void track_minimum_difference(const TreeNode* node, const TreeNode*& previous, int& best) {
    if (node == nullptr) {
        return;
    }

    track_minimum_difference(node->left, previous, best);
    if (previous != nullptr) {
        best = std::min(best, node->val - previous->val);
    }
    previous = node;
    track_minimum_difference(node->right, previous, best);
}

}  // namespace

class Solution {
public:
    auto getMinimumDifference(TreeNode* root) -> int {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        const TreeNode* previous = nullptr;
        int best = std::numeric_limits<int>::max();
        track_minimum_difference(root, previous, best);
        return best;
    }
};
