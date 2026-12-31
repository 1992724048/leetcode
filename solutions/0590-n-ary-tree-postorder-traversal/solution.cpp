#include <algorithm>
#include <vector>

class Solution {
public:
    auto postorder(Node* root) -> std::vector<int> {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        std::vector<int> values;
        if (root == nullptr) {
            return values;
        }

        std::vector<Node*> stack;
        stack.push_back(root);

        while (!stack.empty()) {
            Node* node = stack.back();
            stack.pop_back();
            values.push_back(node->val);

            for (Node* child : node->children) {
                stack.push_back(child);
            }
        }

        std::ranges::reverse(values);
        return values;
    }
};
