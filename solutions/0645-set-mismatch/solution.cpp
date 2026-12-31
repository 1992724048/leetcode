#include <cstddef>
#include <cstdlib>
#include <vector>

class Solution {
public:
    auto findErrorNums(std::vector<int>& nums) -> std::vector<int> {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        int duplicate = 0;
        for (const int value : nums) {
            const auto index = static_cast<std::size_t>(std::abs(value) - 1);
            if (nums[index] < 0) {
                duplicate = std::abs(value);
            } else {
                nums[index] = -nums[index];
            }
        }

        int missing = 0;
        for (std::size_t index = 0; index < nums.size(); ++index) {
            if (nums[index] > 0) {
                missing = static_cast<int>(index) + 1;
                break;
            }
        }

        return {duplicate, missing};
    }
};
