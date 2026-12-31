#include <cstddef>
#include <vector>

class Solution {
public:
    auto findTarget(TreeNode* root, int k) -> bool {  // NOLINT(readability-convert-member-functions-to-static, readability-identifier-length): LeetCode template requires a non-static member function and parameter name k
        std::vector<int> values;
        collect_inorder(root, values);

        std::size_t left = 0;
        std::size_t right = values.size() - 1;
        while (left < right) {
            const int sum = values[left] + values[right];
            if (sum == k) {
                return true;
            }

            if (sum < k) {
                ++left;
            } else {
                --right;
            }
        }

        return false;
    }

private:
    static auto collect_inorder(TreeNode* node, std::vector<int>& values) -> void {
        if (node == nullptr) {
            return;
        }

        collect_inorder(node->left, values);
        values.push_back(node->val);
        collect_inorder(node->right, values);
    }
};
