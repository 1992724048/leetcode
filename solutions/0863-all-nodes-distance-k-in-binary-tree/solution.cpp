#include <array>
#include <cstddef>
#include <queue>
#include <unordered_map>
#include <unordered_set>
#include <vector>

class Solution {
public:
    auto distanceK(TreeNode* root, TreeNode* target_node, int distance) -> std::vector<int> {  // NOLINT(readability-convert-member-functions-to-static,performance-unnecessary-value-param,bugprone-easily-swappable-parameters): LeetCode template requires a non-static member function with the fixed parameter order
        std::unordered_map<TreeNode*, TreeNode*> parents;
        parents[root] = nullptr;
        std::vector<TreeNode*> stack{root};
        while (!stack.empty()) {
            TreeNode* node = stack.back();
            stack.pop_back();
            for (TreeNode* child : {node->left, node->right}) {
                if (child != nullptr) {
                    parents[child] = node;
                    stack.push_back(child);
                }
            }
        }

        std::unordered_set<TreeNode*> visited;
        visited.insert(target_node);
        std::queue<TreeNode*> frontier;
        frontier.push(target_node);
        int steps = 0;
        while (!frontier.empty()) {
            if (steps == distance) {
                std::vector<int> answer;
                answer.reserve(frontier.size());
                while (!frontier.empty()) {
                    answer.push_back(frontier.front()->val);
                    frontier.pop();
                }
                return answer;
            }

            const std::size_t level_size = frontier.size();
            for (std::size_t index = 0; index < level_size; ++index) {
                TreeNode* node = frontier.front();
                frontier.pop();
                const std::array<TreeNode*, 3> neighbors{node->left, node->right, parents[node]};
                for (TreeNode* neighbor : neighbors) {
                    if (neighbor != nullptr && visited.insert(neighbor).second) {
                        frontier.push(neighbor);
                    }
                }
            }
            ++steps;
        }

        return {};
    }
};
