class Solution {
public:
    auto addTwoNumbers(ListNode* list1, ListNode* list2) -> ListNode* {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        constexpr int decimal_base = 10;

        ListNode dummy_head;
        ListNode* tail = &dummy_head;
        const ListNode* cursor1 = list1;
        const ListNode* cursor2 = list2;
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

            const int digit = digit_sum % decimal_base;
            carry = digit_sum / decimal_base;

            tail->next = new ListNode(digit);
            tail = tail->next;
        }

        return dummy_head.next;
    }
};
