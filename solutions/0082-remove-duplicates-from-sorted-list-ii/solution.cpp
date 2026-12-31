#include <cstddef>

class Solution {
public:
    auto deleteDuplicates(ListNode* head) -> ListNode* {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        ListNode dummy{0, head};
        ListNode* last_unique = &dummy;
        ListNode* current = head;

        while (current != nullptr) {
            if (current->next != nullptr && current->next->val == current->val) {
                const int duplicate_value = current->val;
                while (current != nullptr && current->val == duplicate_value) {
                    ListNode* next_node = current->next;
                    delete current;
                    current = next_node;
                }

                last_unique->next = current;
            } else {
                last_unique = current;
                current = current->next;
            }
        }

        return dummy.next;
    }
};
