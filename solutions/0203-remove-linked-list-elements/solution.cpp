#include <cstddef>

class Solution {
public:
    auto removeElements(ListNode* head, int val) -> ListNode* {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        ListNode dummy{0};
        ListNode* tail = &dummy;

        for (ListNode* node = head; node != nullptr; node = node->next) {
            if (node->val == val) {
                continue;
            }

            tail->next = node;
            tail = node;
        }

        tail->next = nullptr;
        return dummy.next;
    }
};
