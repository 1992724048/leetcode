class Solution {
public:
    ListNode* addTwoNumbers(ListNode* l1, ListNode* l2) {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        ListNode dummy_head;
        ListNode* tail = &dummy_head;
        const ListNode* cursor1 = l1;
        const ListNode* cursor2 = l2;
        int carry = 0;

        while (cursor1 != nullptr || cursor2 != nullptr || carry != 0) {
            int digit_sum = carry;
            if (cursor1 != nullptr) {
                digit_sum += cursor1->val;
                cursor1 = cursor1->next;
            }
            if (cursor2 != nullptr) {
                digit_sum += cursor2->val;
                cursor2 = cursor2->next;
            }

            const int digit = digit_sum % 10;
            carry = digit_sum / 10;

            tail->next = new ListNode(digit);
            tail = tail->next;
        }

        return dummy_head.next;
    }
};
