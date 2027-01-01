namespace {

// Returns 0 when the node still needs a camera on its parent, 1 when the node is
// already monitored, and 2 when a camera is installed on the node itself.
auto cover_subtree(TreeNode* node, int& camera_count) -> int {
    if (node == nullptr) {
        return 1;
    }
    const int left_state = cover_subtree(node->left, camera_count);
    const int right_state = cover_subtree(node->right, camera_count);
    if (left_state == 0 || right_state == 0) {
        ++camera_count;
        return 2;
    }
    if (left_state == 2 || right_state == 2) {
        return 1;
    }
    return 0;
}

}  // namespace

class Solution {
public:
    auto minCameraCover(TreeNode* root) -> int {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        int camera_count = 0;
        if (cover_subtree(root, camera_count) == 0) {
            ++camera_count;
        }
        return camera_count;
    }
};
