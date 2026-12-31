#include <cstddef>

class Solution {
public:
    auto reverseBetween(ListNode* head, int left, int right) -> ListNode* {  // NOLINT(readability-convert-member-functions-to-static,bugprone-easily-swappable-parameters): LeetCode template requires a non-static member function with a fixed parameter order
        ListNode dummy{0, head};
        ListNode* before_range = &dummy;

        for (int position = 1; position < left; ++position) {
            before_range = before_range->next;
        }

        ListNode* range_head = before_range->next;
        ListNode* previous = nullptr;
        ListNode* current = range_head;

        for (int position = left; position <= right; ++position) {
            ListNode* next_node = current->next;
            current->next = previous;
            previous = current;
            current = next_node;
        }

        before_range->next = previous;
        range_head->next = current;

        return dummy.next;
    }
};
