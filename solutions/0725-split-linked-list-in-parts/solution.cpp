#include <cstddef>
#include <vector>

class Solution {
public:
    auto splitListToParts(ListNode* head, int part_count) -> std::vector<ListNode*> {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        int node_count = 0;
        for (ListNode* node = head; node != nullptr; node = node->next) {
            ++node_count;
        }

        std::vector<ListNode*> parts(static_cast<std::size_t>(part_count), nullptr);
        ListNode* current = head;
        for (int part = 0; part < part_count; ++part) {
            if (current == nullptr) {
                break;
            }

            parts[static_cast<std::size_t>(part)] = current;
            const int part_length = (node_count / part_count) + (part < (node_count % part_count) ? 1 : 0);
            for (int step = 1; step < part_length && current->next != nullptr; ++step) {
                current = current->next;
            }

            ListNode* following = current->next;
            current->next = nullptr;
            current = following;
        }

        return parts;
    }
};
