namespace {

auto clone_tree(const Node* node) -> Node* {
    if (node->isLeaf) {
        return new Node(node->val, true);
    }

    Node* top_left = clone_tree(node->topLeft);
    Node* top_right = clone_tree(node->topRight);
    Node* bottom_left = clone_tree(node->bottomLeft);
    Node* bottom_right = clone_tree(node->bottomRight);

    return new Node(false, false, top_left, top_right, bottom_left, bottom_right);
}

}  // namespace

class Solution {
public:
    auto intersect(Node* quad_tree1, Node* quad_tree2) -> Node* {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        if (quad_tree1->isLeaf) {
            if (quad_tree1->val) {
                return new Node(true, true);
            }
            return clone_tree(quad_tree2);
        }
        if (quad_tree2->isLeaf) {
            if (quad_tree2->val) {
                return new Node(true, true);
            }
            return clone_tree(quad_tree1);
        }

        Node* top_left = intersect(quad_tree1->topLeft, quad_tree2->topLeft);
        Node* top_right = intersect(quad_tree1->topRight, quad_tree2->topRight);
        Node* bottom_left = intersect(quad_tree1->bottomLeft, quad_tree2->bottomLeft);
        Node* bottom_right = intersect(quad_tree1->bottomRight, quad_tree2->bottomRight);

        const bool uniform = top_left->isLeaf && top_right->isLeaf && bottom_left->isLeaf && bottom_right->isLeaf
            && top_left->val == top_right->val && top_left->val == bottom_left->val && top_left->val == bottom_right->val;
        if (uniform) {
            const bool merged_val = top_left->val;
            delete top_left;
            delete top_right;
            delete bottom_left;
            delete bottom_right;
            return new Node(merged_val, true);
        }

        return new Node(false, false, top_left, top_right, bottom_left, bottom_right);
    }
};
