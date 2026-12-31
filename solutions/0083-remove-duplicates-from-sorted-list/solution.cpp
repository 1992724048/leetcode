#include <cstddef>

class Solution {
public:
    auto deleteDuplicates(ListNode* head) -> ListNode* {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        ListNode* current = head;

        while (current != nullptr && current->next != nullptr) {
            if (current->next->val == current->val) {
                ListNode* duplicate = current->next;
                current->next = duplicate->next;
                delete duplicate;
            } else {
                current = current->next;
            }
        }

        return head;
    }
};
