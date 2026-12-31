#include <cstddef>
#include <vector>

namespace {

constexpr int decimal_base = 10;

auto collect_digits(const ListNode* head) -> std::vector<int> {
    std::vector<int> digits;
    for (const ListNode* node = head; node != nullptr; node = node->next) {
        digits.push_back(node->val);
    }

    return digits;
}

}  // namespace

class Solution {
public:
    auto addTwoNumbers(ListNode* list1, ListNode* list2) -> ListNode* {  // NOLINT(readability-convert-member-functions-to-static,bugprone-easily-swappable-parameters): LeetCode template requires a non-static member function with the two list parameters
        const std::vector<int> digits1 = collect_digits(list1);
        const std::vector<int> digits2 = collect_digits(list2);

        ListNode* head = nullptr;
        std::size_t index1 = digits1.size();
        std::size_t index2 = digits2.size();
        int carry = 0;

        while (index1 > 0 || index2 > 0 || carry > 0) {
            int sum = carry;
            if (index1 > 0) {
                --index1;
                sum += digits1.at(index1);
            }
            if (index2 > 0) {
                --index2;
                sum += digits2.at(index2);
            }

            carry = sum / decimal_base;
            head = new ListNode(sum % decimal_base, head);
        }

        return head;
    }
};
