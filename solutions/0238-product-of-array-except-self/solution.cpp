#include <cstddef>
#include <vector>

class Solution {
public:
    auto productExceptSelf(std::vector<int>& nums) -> std::vector<int> {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template fixes the non-static member signature
        const std::size_t count = nums.size();
        std::vector<int> answer(count, 1);

        int prefix_product = 1;
        for (std::size_t index = 0; index < count; ++index) {
            answer[index] = prefix_product;
            prefix_product *= nums[index];
        }

        int suffix_product = 1;
        for (std::size_t index = count; index > 0; --index) {
            const std::size_t current = index - 1;
            answer[current] *= suffix_product;
            suffix_product *= nums[current];
        }

        return answer;
    }
};
