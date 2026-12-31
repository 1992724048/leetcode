#include <limits>

class Solution {
public:
    auto findSecondMinimumValue(TreeNode* root) -> int {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        if (root == nullptr) {
            return -1;
        }

        const int smallest = root->val;
        long long second = std::numeric_limits<long long>::max();
        collect(root, smallest, second);
        if (second == std::numeric_limits<long long>::max()) {
            return -1;
        }

        return static_cast<int>(second);
    }

private:
    static auto collect(TreeNode* node, const int smallest, long long& second) -> void {
        if (node == nullptr) {
            return;
        }

        if (node->val > smallest && node->val < second) {
            second = node->val;
        }

        collect(node->left, smallest, second);
        collect(node->right, smallest, second);
    }
};
