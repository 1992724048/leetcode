class Solution {
public:
    auto deleteNode(ListNode* node) -> void {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template fixes the non-static member signature
        node->val = node->next->val;
        node->next = node->next->next;
    }
};
