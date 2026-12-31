#include <cstddef>
#include <vector>

namespace {

auto is_uniform(const std::vector<std::vector<int>>& grid, std::size_t top, std::size_t left, std::size_t size) -> bool {
    const int value = grid.at(top).at(left);

    for (std::size_t row = top; row < top + size; ++row) {
        for (std::size_t col = left; col < left + size; ++col) {
            if (grid.at(row).at(col) != value) {
                return false;
            }
        }
    }

    return true;
}

auto build_quad_tree(const std::vector<std::vector<int>>& grid, std::size_t top, std::size_t left, std::size_t size) -> Node* {
    if (is_uniform(grid, top, left, size)) {
        return new Node(grid.at(top).at(left) != 0, true);
    }

    const std::size_t half = size / 2;
    Node* top_left = build_quad_tree(grid, top, left, half);
    Node* top_right = build_quad_tree(grid, top, left + half, half);
    Node* bottom_left = build_quad_tree(grid, top + half, left, half);
    Node* bottom_right = build_quad_tree(grid, top + half, left + half, half);

    return new Node(true, false, top_left, top_right, bottom_left, bottom_right);
}

}  // namespace

class Solution {
public:
    auto construct(std::vector<std::vector<int>>& grid) -> Node* {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        return build_quad_tree(grid, 0, 0, grid.size());
    }
};
