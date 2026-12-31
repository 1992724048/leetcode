#include <cstddef>
#include <utility>

namespace {

// Cuts the first `count` nodes off the list at `head` and returns the head of the remainder.
auto split_prefix(ListNode* head, int count) -> ListNode* {
    ListNode* tail = head;
    for (int index = 1; index < count && tail != nullptr; ++index) {
        tail = tail->next;
    }

    if (tail == nullptr) {
        return nullptr;
    }

    ListNode* remainder = tail->next;
    tail->next = nullptr;
    return remainder;
}

// Merges two sorted lists and returns the merged head and its tail node.
auto merge_sorted_lists(ListNode* left, ListNode* right) -> std::pair<ListNode*, ListNode*> {  // NOLINT(bugprone-easily-swappable-parameters): left and right are symmetric sorted inputs, order only breaks ties
    ListNode dummy{0};
    ListNode* tail = &dummy;

    while (left != nullptr && right != nullptr) {
        if (left->val <= right->val) {
            tail->next = left;
            left = left->next;
        } else {
            tail->next = right;
            right = right->next;
        }
        tail = tail->next;
    }

    tail->next = (left != nullptr) ? left : right;
    while (tail->next != nullptr) {
        tail = tail->next;
    }

    return {dummy.next, tail};
}

}  // namespace

class Solution {
public:
    auto sortList(ListNode* head) -> ListNode* {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        int node_count = 0;
        for (const ListNode* node = head; node != nullptr; node = node->next) {
            ++node_count;
        }

        ListNode dummy{0};
        dummy.next = head;

        for (int block_size = 1; block_size < node_count; block_size *= 2) {
            ListNode* previous_tail = &dummy;
            ListNode* current = dummy.next;

            while (current != nullptr) {
                ListNode* left = current;
                ListNode* right = split_prefix(left, block_size);
                current = split_prefix(right, block_size);

                const auto [merged_head, merged_tail] = merge_sorted_lists(left, right);
                previous_tail->next = merged_head;
                previous_tail = merged_tail;
            }
        }

        return dummy.next;
    }
};
