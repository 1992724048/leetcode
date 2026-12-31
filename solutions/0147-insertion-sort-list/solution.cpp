#include <cstddef>

class Solution {
public:
    auto insertionSortList(ListNode* head) -> ListNode* {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        ListNode dummy{0};
        ListNode* current = head;

        while (current != nullptr) {
            ListNode* next_node = current->next;

            ListNode* insert_after = &dummy;
            while (insert_after->next != nullptr && insert_after->next->val <= current->val) {
                insert_after = insert_after->next;
            }

            current->next = insert_after->next;
            insert_after->next = current;
            current = next_node;
        }

        return dummy.next;
    }
};
