#include <cstddef>
#include <queue>
#include <utility>
#include <vector>

class Solution {
public:
    auto levelOrder(Node* root) -> std::vector<std::vector<int>> {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        std::vector<std::vector<int>> levels;
        if (root == nullptr) {
            return levels;
        }

        std::queue<Node*> pending;
        pending.push(root);

        while (!pending.empty()) {
            const std::size_t level_size = pending.size();
            std::vector<int> level_values;
            level_values.reserve(level_size);

            for (std::size_t i = 0; i < level_size; ++i) {
                Node* node = pending.front();
                pending.pop();
                level_values.push_back(node->val);

                for (Node* child : node->children) {
                    pending.push(child);
                }
            }

            levels.push_back(std::move(level_values));
        }

        return levels;
    }
};
