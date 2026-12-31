#include <cstddef>

class Solution {
public:
    auto oddEvenList(ListNode* head) -> ListNode* {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        if (head == nullptr || head->next == nullptr) {
            return head;
        }

        ListNode* odd_tail = head;
        ListNode* even_head = head->next;
        ListNode* even_tail = even_head;

        while (even_tail != nullptr && even_tail->next != nullptr) {
            odd_tail->next = even_tail->next;
            odd_tail = odd_tail->next;
            even_tail->next = odd_tail->next;
            even_tail = even_tail->next;
        }

        odd_tail->next = even_head;
        return head;
    }
};
