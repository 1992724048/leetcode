#include <cstddef>
#include <unordered_map>

class Solution {
public:
    auto removeZeroSumSublists(ListNode* head) -> ListNode* {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        ListNode sentinel(0, head);
        std::unordered_map<int, ListNode*> last_node_with_sum;
        last_node_with_sum[0] = &sentinel;

        int prefix_sum = 0;
        for (ListNode* node = head; node != nullptr; node = node->next) {
            prefix_sum += node->val;
            last_node_with_sum[prefix_sum] = node;
        }

        prefix_sum = 0;
        for (ListNode* node = &sentinel; node != nullptr; node = node->next) {
            prefix_sum += node->val;
            ListNode* target = last_node_with_sum[prefix_sum];
            if (target != node) {
                node->next = target->next;
            }
        }

        return sentinel.next;
    }
};
