#include <cstddef>

class Solution {
public:
    auto getIntersectionNode(ListNode* head_a, ListNode* head_b) -> ListNode* {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        if (head_a == nullptr || head_b == nullptr) {
            return nullptr;
        }

        ListNode* pointer_a = head_a;
        ListNode* pointer_b = head_b;

        while (pointer_a != pointer_b) {
            pointer_a = pointer_a == nullptr ? head_b : pointer_a->next;
            pointer_b = pointer_b == nullptr ? head_a : pointer_b->next;
        }

        return pointer_a;
    }
};
