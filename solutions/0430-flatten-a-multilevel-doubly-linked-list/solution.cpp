class Solution {
public:
    auto flatten(Node* head) -> Node* {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        Node* current = head;

        while (current != nullptr) {
            if (current->child == nullptr) {
                current = current->next;
                continue;
            }

            Node* child_head = current->child;
            Node* child_tail = child_head;
            while (child_tail->next != nullptr) {
                child_tail = child_tail->next;
            }

            child_tail->next = current->next;
            if (current->next != nullptr) {
                current->next->prev = child_tail;
            }

            current->next = child_head;
            child_head->prev = current;
            current->child = nullptr;

            current = current->next;
        }

        return head;
    }
};
