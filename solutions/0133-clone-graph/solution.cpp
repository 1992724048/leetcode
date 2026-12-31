#include <cstddef>
#include <unordered_map>
#include <vector>

class Solution {
public:
    auto cloneGraph(Node* node) -> Node* {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        if (node == nullptr) {
            return nullptr;
        }

        std::unordered_map<Node*, Node*> cloned;
        cloned.emplace(node, new Node{node->val});

        std::vector<Node*> pending{node};
        while (!pending.empty()) {
            Node* original = pending.back();
            pending.pop_back();
            Node* copy = cloned.at(original);

            for (Node* neighbor : original->neighbors) {
                const auto existing = cloned.find(neighbor);
                Node* neighbor_copy = nullptr;

                if (existing == cloned.end()) {
                    neighbor_copy = new Node{neighbor->val};
                    cloned.emplace(neighbor, neighbor_copy);
                    pending.push_back(neighbor);
                } else {
                    neighbor_copy = existing->second;
                }

                copy->neighbors.push_back(neighbor_copy);
            }
        }

        return cloned.at(node);
    }
};
