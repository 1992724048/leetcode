class Solution {
public:
    auto addTwoNumbers(ListNode* list1, ListNode* list2) -> ListNode* {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        constexpr int decimal_base = 10;

        if (list1 == nullptr) {
            return list2;
        }
        if (list2 == nullptr) {
            return list1;
        }

        ListNode* const head = list1;
        // The original list2 head node is discarded by the merge loop; keep it as a spare node for a final carry digit.
        ListNode* const spare = list2;
        ListNode* tail = nullptr;
        int carry = 0;

        while (list1 != nullptr && list2 != nullptr) {
            const int sum = list1->val + list2->val + carry;
            if (sum >= decimal_base) {
                list1->val = sum - decimal_base;
                carry = 1;
            } else {
                list1->val = sum;
                carry = 0;
            }
            tail = list1;
            list1 = list1->next;
            list2 = list2->next;
        }

        if (list1 == nullptr && list2 != nullptr) {
            tail->next = list2;
            list1 = list2;
        }

        while (carry != 0 && list1 != nullptr) {
            if (list1->val == decimal_base - 1) {
                list1->val = 0;
            } else {
                ++list1->val;
                carry = 0;
            }
            tail = list1;
            list1 = list1->next;
        }

        if (carry != 0) {
            tail->next = spare;
            spare->val = carry;
            spare->next = nullptr;
        }

        return head;
    }
};
