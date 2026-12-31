#include <algorithm>
#include <cstddef>
#include <string>
#include <vector>

namespace {

auto tree_height(TreeNode* node) -> int {
    if (node == nullptr) {
        return -1;
    }

    return 1 + std::max(tree_height(node->left), tree_height(node->right));
}

auto place_node(TreeNode* node, const int row, const int column, const int height, std::vector<std::vector<std::string>>& grid) -> void {  // NOLINT(bugprone-easily-swappable-parameters): row, column and height are positioned bounds of the layout matrix
    if (node == nullptr) {
        return;
    }

    grid.at(static_cast<std::size_t>(row)).at(static_cast<std::size_t>(column)) = std::to_string(node->val);
    if (row == height) {
        return;
    }

    const int offset = 1 << (height - row - 1);
    place_node(node->left, row + 1, column - offset, height, grid);
    place_node(node->right, row + 1, column + offset, height, grid);
}

}  // namespace

class Solution {
public:
    auto printTree(TreeNode* root) -> std::vector<std::vector<std::string>> {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        const int height = tree_height(root);
        const int rows = height + 1;
        const int columns = (1 << rows) - 1;
        std::vector<std::vector<std::string>> grid(static_cast<std::size_t>(rows), std::vector<std::string>(static_cast<std::size_t>(columns)));
        place_node(root, 0, (columns - 1) / 2, height, grid);

        return grid;
    }
};
