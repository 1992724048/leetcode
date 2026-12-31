#include <cstddef>

class Solution {
public:
    auto connect(Node* root) -> Node* {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        Node* level_start = root;

        while (level_start != nullptr) {
            Node dummy;
            Node* tail = &dummy;
            Node* current = level_start;

            while (current != nullptr) {
                if (current->left != nullptr) {
                    tail->next = current->left;
                    tail = current->left;
                }

                if (current->right != nullptr) {
                    tail->next = current->right;
                    tail = current->right;
                }

                current = current->next;
            }

            level_start = dummy.next;
        }

        return root;
    }
};
