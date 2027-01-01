#include <cstddef>
#include <limits>
#include <vector>

class Solution {
public:
    auto bstFromPreorder(std::vector<int>& preorder) -> TreeNode* {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        std::size_t index = 0;
        return build_subtree(preorder, index, std::numeric_limits<int>::max());
    }

private:
    static auto build_subtree(const std::vector<int>& preorder, std::size_t& index, int upper_bound) -> TreeNode* {
        if (index >= preorder.size() || preorder[index] > upper_bound) {
            return nullptr;
        }

        auto* node = new TreeNode(preorder[index]);
        ++index;
        node->left = build_subtree(preorder, index, node->val);
        node->right = build_subtree(preorder, index, upper_bound);

        return node;
    }
};
