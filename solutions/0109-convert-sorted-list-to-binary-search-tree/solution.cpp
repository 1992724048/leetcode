namespace {

auto build_balanced_tree(ListNode* head) -> TreeNode* {
    if (head == nullptr) {
        return nullptr;
    }

    ListNode* middle = head;
    ListNode* fast = head;
    ListNode* previous = nullptr;

    while (fast != nullptr && fast->next != nullptr) {
        previous = middle;
        middle = middle->next;
        fast = fast->next->next;
    }

    auto* root = new TreeNode{middle->val};
    if (previous != nullptr) {
        previous->next = nullptr;
        root->left = build_balanced_tree(head);
    }

    root->right = build_balanced_tree(middle->next);
    return root;
}

}  // namespace

class Solution {
public:
    auto sortedListToBST(ListNode* head) -> TreeNode* {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        return build_balanced_tree(head);
    }
};
