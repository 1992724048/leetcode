#include <algorithm>
#include <limits>

namespace {

void visit_in_order(const TreeNode* node, const TreeNode*& previous, int& best) {
    if (node == nullptr) {
        return;
    }

    visit_in_order(node->left, previous, best);
    if (previous != nullptr) {
        best = std::min(best, node->val - previous->val);
    }
    previous = node;
    visit_in_order(node->right, previous, best);
}

}  // namespace

class Solution {
public:
    auto minDiffInBST(TreeNode* root) -> int {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        const TreeNode* previous = nullptr;
        int best = std::numeric_limits<int>::max();
        visit_in_order(root, previous, best);
        return best;
    }
};
