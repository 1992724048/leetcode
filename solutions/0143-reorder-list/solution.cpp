#include <cstddef>

namespace {

auto reverse_list(ListNode* head) -> ListNode* {
    ListNode* previous = nullptr;
    ListNode* current = head;

    while (current != nullptr) {
        ListNode* next_node = current->next;
        current->next = previous;
        previous = current;
        current = next_node;
    }

    return previous;
}

}  // namespace

class Solution {
public:
    auto reorderList(ListNode* head) -> void {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        if (head == nullptr || head->next == nullptr) {
            return;
        }

        ListNode* slow = head;
        ListNode* fast = head;
        while (fast->next != nullptr && fast->next->next != nullptr) {
            slow = slow->next;
            fast = fast->next->next;
        }

        ListNode* reversed_half = slow->next;
        slow->next = nullptr;
        ListNode* second = reverse_list(reversed_half);

        ListNode* first = head;
        while (second != nullptr) {
            ListNode* first_next = first->next;
            ListNode* second_next = second->next;
            first->next = second;
            second->next = first_next;
            first = first_next;
            second = second_next;
        }
    }
};
