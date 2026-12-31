#include <algorithm>

namespace {

auto subtree_depth(const Node* node) -> int {
    if (node == nullptr) {
        return 0;
    }

    int deepest_child = 0;
    for (const Node* child : node->children) {
        deepest_child = std::max(deepest_child, subtree_depth(child));
    }

    return deepest_child + 1;
}

}  // namespace

class Solution {
public:
    auto maxDepth(Node* root) -> int {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        return subtree_depth(root);
    }
};
