#include <cstddef>
#include <vector>

class Solution {
public:
    auto nextLargerNodes(ListNode* head) -> std::vector<int> {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        std::vector<int> values;
        for (const ListNode* node = head; node != nullptr; node = node->next) {
            values.push_back(node->val);
        }

        std::vector<int> result(values.size(), 0);
        std::vector<std::size_t> unresolved;
        for (std::size_t index = 0; index < values.size(); ++index) {
            while (!unresolved.empty() && values[unresolved.back()] < values[index]) {
                result[unresolved.back()] = values[index];
                unresolved.pop_back();
            }

            unresolved.push_back(index);
        }

        return result;
    }
};
