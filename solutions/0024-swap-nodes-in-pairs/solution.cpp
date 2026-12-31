class Solution {
public:
    auto swapPairs(ListNode* head) -> ListNode* {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        ListNode dummy_head;
        dummy_head.next = head;
        ListNode* previous = &dummy_head;

        while (previous->next != nullptr && previous->next->next != nullptr) {
            ListNode* first = previous->next;
            ListNode* second = first->next;

            first->next = second->next;
            second->next = first;
            previous->next = second;

            previous = first;
        }

        return dummy_head.next;
    }
};
