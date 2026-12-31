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
#include <cstddef>
#include <random>
#include <vector>

class Solution {
public:
    Solution(ListNode* head) {
        for (const ListNode* node = head; node != nullptr; node = node->next) {
            values_.push_back(node->val);
        }
    }

    auto getRandom() -> int {
        std::uniform_int_distribution<std::size_t> distribution(0, values_.size() - 1);
        return values_[distribution(generator_)];
    }

private:
    std::vector<int> values_;
    std::mt19937 generator_{std::random_device{}()};
};
