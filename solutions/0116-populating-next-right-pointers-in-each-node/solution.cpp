#include <cstddef>

class Solution {
public:
    auto connect(Node* root) -> Node* {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        Node* level_start = root;

        while (level_start != nullptr && level_start->left != nullptr) {
            Node* current = level_start;

            while (current != nullptr) {
                current->left->next = current->right;

                if (current->next != nullptr) {
                    current->right->next = current->next->left;
                }

                current = current->next;
            }

            level_start = level_start->left;
        }

        return root;
    }
};
