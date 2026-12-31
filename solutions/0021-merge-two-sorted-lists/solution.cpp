class Solution {
public:
    auto mergeTwoLists(ListNode* list1, ListNode* list2) -> ListNode* {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        ListNode dummy_head;
        ListNode* tail = &dummy_head;

        while (list1 != nullptr && list2 != nullptr) {
            if (list1->val <= list2->val) {
                tail->next = list1;
                list1 = list1->next;
            } else {
                tail->next = list2;
                list2 = list2->next;
            }

            tail = tail->next;
        }

        tail->next = (list1 != nullptr) ? list1 : list2;

        return dummy_head.next;
    }
};
