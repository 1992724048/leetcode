#include <cstdint>
#include <unordered_map>

class Solution {
public:
    auto pathSum(TreeNode* root, int target_sum) -> int {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        std::unordered_map<std::int64_t, int> prefix_counts;
        prefix_counts.emplace(0, 1);

        return count_paths(root, 0, static_cast<std::int64_t>(target_sum), prefix_counts);
    }

private:
    static auto count_paths(TreeNode* node, std::int64_t current_sum, std::int64_t target, std::unordered_map<std::int64_t, int>& prefix_counts) -> int {  // NOLINT(bugprone-easily-swappable-parameters): the running prefix sum and the target sum are positional arguments of this recursion helper
        if (node == nullptr) {
            return 0;
        }

        current_sum += node->val;
        int path_count = 0;
        const auto matched = prefix_counts.find(current_sum - target);
        if (matched != prefix_counts.end()) {
            path_count = matched->second;
        }

        ++prefix_counts[current_sum];
        path_count += count_paths(node->left, current_sum, target, prefix_counts);
        path_count += count_paths(node->right, current_sum, target, prefix_counts);

        const auto current = prefix_counts.find(current_sum);
        --current->second;
        if (current->second == 0) {
            prefix_counts.erase(current);
        }

        return path_count;
    }
};
