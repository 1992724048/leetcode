#include <algorithm>
#include <unordered_map>
#include <vector>

namespace {

auto accumulate_subtree_sum(TreeNode* node, std::unordered_map<int, int>& frequencies, int& max_frequency) -> int {
    if (node == nullptr) {
        return 0;
    }

    const int left_sum = accumulate_subtree_sum(node->left, frequencies, max_frequency);
    const int right_sum = accumulate_subtree_sum(node->right, frequencies, max_frequency);
    const int subtree_sum = node->val + left_sum + right_sum;

    const int frequency = ++frequencies[subtree_sum];
    max_frequency = std::max(max_frequency, frequency);

    return subtree_sum;
}

}  // namespace

class Solution {
public:
    auto findFrequentTreeSum(TreeNode* root) -> std::vector<int> {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        std::unordered_map<int, int> frequencies;
        int max_frequency = 0;
        accumulate_subtree_sum(root, frequencies, max_frequency);

        std::vector<int> most_frequent;
        for (const auto& [subtree_sum, frequency] : frequencies) {
            if (frequency == max_frequency) {
                most_frequent.push_back(subtree_sum);
            }
        }

        return most_frequent;
    }
};
