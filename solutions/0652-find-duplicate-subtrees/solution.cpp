#include <string>
#include <unordered_map>
#include <vector>

class Solution {
public:
    auto findDuplicateSubtrees(TreeNode* root) -> std::vector<TreeNode*> {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        std::unordered_map<std::string, int> frequency;
        std::vector<TreeNode*> duplicates;
        serialize(root, frequency, duplicates);

        return duplicates;
    }

private:
    static auto serialize(TreeNode* node, std::unordered_map<std::string, int>& frequency, std::vector<TreeNode*>& duplicates) -> std::string {
        if (node == nullptr) {
            return "#";
        }

        std::string key = std::to_string(node->val) + "," + serialize(node->left, frequency, duplicates) + "," + serialize(node->right, frequency, duplicates);
        const int count = ++frequency[key];
        if (count == 2) {
            duplicates.push_back(node);
        }

        return key;
    }
};
