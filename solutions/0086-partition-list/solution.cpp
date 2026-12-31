class Solution {
public:
    auto partition(ListNode* head, int x) -> ListNode* {  // NOLINT(readability-convert-member-functions-to-static,readability-identifier-length): LeetCode template fixes the non-static member signature and parameter names
        ListNode less_dummy;
        ListNode greater_or_equal_dummy;
        ListNode* less_tail = &less_dummy;
        ListNode* greater_or_equal_tail = &greater_or_equal_dummy;

        for (ListNode* node = head; node != nullptr; node = node->next) {
            if (node->val < x) {
                less_tail->next = node;
                less_tail = node;
            } else {
                greater_or_equal_tail->next = node;
                greater_or_equal_tail = node;
            }
        }

        greater_or_equal_tail->next = nullptr;
        less_tail->next = greater_or_equal_dummy.next;

        return less_dummy.next;
    }
};
