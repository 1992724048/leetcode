#include <cstddef>
#include <unordered_set>
#include <vector>

/**
 * Definition for singly-linked list.
 * struct ListNode {
 *     int val;
 *     ListNode *next;
 *     ListNode() : val(0), next(nullptr) {}
 *     ListNode(int x) : val(x), next(nullptr) {}
 *     ListNode(int x, ListNode *next) : val(x), next(next) {}
 * };
 */
class Solution {
public:
    auto numComponents(ListNode* head, std::vector<int>& nums) -> int {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        const std::unordered_set<int> wanted(nums.begin(), nums.end());
        int components = 0;
        bool previous_present = false;
        for (const ListNode* node = head; node != nullptr; node = node->next) {
            const bool present = wanted.contains(node->val);
            if (present && !previous_present) {
                ++components;
            }
            previous_present = present;
        }

        return components;
    }
};
