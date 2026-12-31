#include <cstddef>

class Solution {
public:
    auto copyRandomList(Node* head) -> Node* {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        if (head == nullptr) {
            return nullptr;
        }

        for (Node* original = head; original != nullptr; original = original->next->next) {
            Node* copied = new Node(original->val);
            copied->next = original->next;
            original->next = copied;
        }

        for (Node* original = head; original != nullptr; original = original->next->next) {
            Node* copied = original->next;
            if (original->random != nullptr) {
                copied->random = original->random->next;
            }
        }

        Node* copied_head = head->next;
        for (Node* original = head; original != nullptr; original = original->next) {
            Node* copied = original->next;
            original->next = copied->next;
            copied->next = (copied->next != nullptr) ? copied->next->next : nullptr;
        }

        return copied_head;
    }
};
