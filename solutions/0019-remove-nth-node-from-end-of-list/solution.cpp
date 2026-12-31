#include <memory>

class Solution {
public:
    auto removeNthFromEnd(ListNode* head, int nth_from_end) -> ListNode* {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        ListNode dummy_node(0, head);
        ListNode* fast = &dummy_node;
        ListNode* slow = &dummy_node;

        for (int step = 0; step < nth_from_end; ++step) {
            fast = fast->next;
        }

        while (fast->next != nullptr) {
            fast = fast->next;
            slow = slow->next;
        }

        const std::unique_ptr<ListNode> removed_node{slow->next};
        slow->next = removed_node->next;

        return dummy_node.next;
    }
};
