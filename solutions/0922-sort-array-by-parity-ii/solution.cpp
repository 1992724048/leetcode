#include <cstddef>
#include <utility>
#include <vector>

class Solution {
public:
    auto sortArrayByParityII(std::vector<int>& nums) -> std::vector<int> {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        std::size_t even_index = 0;
        std::size_t odd_index = 1;

        while (even_index < nums.size() && odd_index < nums.size()) {
            while (even_index < nums.size() && nums[even_index] % 2 == 0) {
                even_index += 2;
            }
            while (odd_index < nums.size() && nums[odd_index] % 2 != 0) {
                odd_index += 2;
            }
            if (even_index < nums.size() && odd_index < nums.size()) {
                std::swap(nums[even_index], nums[odd_index]);
            }
        }

        return nums;
    }
};
