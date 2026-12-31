#include <queue>
#include <vector>

class Solution {
public:
    auto mergeKLists(std::vector<ListNode*>& lists) -> ListNode* {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        const auto compare = [](const ListNode* lhs, const ListNode* rhs) -> bool {
            return lhs->val > rhs->val;
        };
        std::priority_queue<ListNode*, std::vector<ListNode*>, decltype(compare)> heap(compare);

        for (ListNode* list : lists) {
            if (list != nullptr) {
                heap.push(list);
            }
        }

        ListNode dummy_head;
        ListNode* tail = &dummy_head;

        while (!heap.empty()) {
            ListNode* smallest = heap.top();
            heap.pop();

            tail->next = smallest;
            tail = smallest;

            if (smallest->next != nullptr) {
                heap.push(smallest->next);
            }
        }

        return dummy_head.next;
    }
};
