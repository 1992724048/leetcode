#include <cstddef>

class Solution {
public:
    auto reverseList(ListNode* head) -> ListNode* {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        ListNode* previous = nullptr;
        ListNode* current = head;

        while (current != nullptr) {
            ListNode* next_node = current->next;
            current->next = previous;
            previous = current;
            current = next_node;
        }

        return previous;
    }
};
