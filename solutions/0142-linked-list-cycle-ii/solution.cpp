#include <cstddef>

class Solution {
public:
    auto detectCycle(ListNode* head) -> ListNode* {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        ListNode* slow = head;
        ListNode* fast = head;

        while (fast != nullptr && fast->next != nullptr) {
            slow = slow->next;
            fast = fast->next->next;

            if (slow != fast) {
                continue;
            }

            ListNode* entry = head;
            while (entry != slow) {
                entry = entry->next;
                slow = slow->next;
            }

            return entry;
        }

        return nullptr;
    }
};
