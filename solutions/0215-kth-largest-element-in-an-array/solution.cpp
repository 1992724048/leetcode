#include <cstddef>
#include <functional>
#include <queue>
#include <vector>

class Solution {
public:
    auto findKthLargest(std::vector<int>& nums, int k) -> int {  // NOLINT(readability-convert-member-functions-to-static, readability-identifier-length): LeetCode template fixes the non-static member signature and parameter name
        const auto keep_count = static_cast<std::size_t>(k);
        std::priority_queue<int, std::vector<int>, std::greater<>> top_elements;

        for (const int value : nums) {
            top_elements.push(value);
            if (top_elements.size() > keep_count) {
                top_elements.pop();
            }
        }

        return top_elements.top();
    }
};
