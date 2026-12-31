#include <cstddef>

class Solution {
public:
    auto rotateRight(ListNode* head, int rotate_steps) -> ListNode* {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        if (head == nullptr || head->next == nullptr || rotate_steps == 0) {
            return head;
        }

        std::size_t node_count = 1;
        ListNode* tail = head;
        while (tail->next != nullptr) {
            tail = tail->next;
            ++node_count;
        }

        const std::size_t rotation = static_cast<std::size_t>(rotate_steps) % node_count;
        if (rotation == 0) {
            return head;
        }

        tail->next = head;
        const std::size_t prefix_length = node_count - rotation;
        ListNode* new_tail = head;
        for (std::size_t step = 1; step < prefix_length; ++step) {
            new_tail = new_tail->next;
        }

        ListNode* new_head = new_tail->next;
        new_tail->next = nullptr;

        return new_head;
    }
};
