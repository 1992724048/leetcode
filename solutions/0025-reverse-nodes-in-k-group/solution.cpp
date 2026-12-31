class Solution {
public:
    auto reverseKGroup(ListNode* head, int k) -> ListNode* {  // NOLINT(readability-convert-member-functions-to-static,readability-identifier-length): LeetCode template requires a non-static member function and parameter name k
        ListNode dummy_head;
        dummy_head.next = head;
        ListNode* group_prev = &dummy_head;

        while (true) {
            ListNode* group_end = group_prev;
            for (int step = 0; step < k && group_end != nullptr; ++step) {
                group_end = group_end->next;
            }

            if (group_end == nullptr) {
                break;
            }

            ListNode* next_group = group_end->next;
            ListNode* previous = next_group;
            ListNode* current = group_prev->next;
            while (current != next_group) {
                ListNode* following = current->next;
                current->next = previous;
                previous = current;
                current = following;
            }

            ListNode* first_of_group = group_prev->next;
            group_prev->next = previous;
            group_prev = first_of_group;
        }

        return dummy_head.next;
    }
};
