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
    auto isPalindrome(ListNode* head) -> bool {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        if (head == nullptr || head->next == nullptr) {
            return true;
        }

        ListNode* slow = head;
        ListNode* fast = head;
        while (fast->next != nullptr && fast->next->next != nullptr) {
            slow = slow->next;
            fast = fast->next->next;
        }

        ListNode* reversed_second = reverse_list(slow->next);
        ListNode* left = head;
        ListNode* right = reversed_second;
        bool palindrome = true;
        while (right != nullptr) {
            if (left->val != right->val) {
                palindrome = false;
            }

            left = left->next;
            right = right->next;
        }

        slow->next = reverse_list(reversed_second);

        return palindrome;
    }
};
