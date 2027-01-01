#include <cstddef>
#include <vector>

class Solution {
public:
    auto sortedSquares(std::vector<int>& nums) -> std::vector<int> {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        const std::size_t count = nums.size();
        std::vector<int> result(count, 0);
        std::size_t left = 0;
        std::size_t right = count - 1;

        for (std::size_t position = count; position-- > 0;) {
            const long long left_value = nums[left];
            const long long right_value = nums[right];
            const long long left_square = left_value * left_value;
            const long long right_square = right_value * right_value;
            if (left_square >= right_square) {
                result[position] = static_cast<int>(left_square);
                ++left;
            } else {
                result[position] = static_cast<int>(right_square);
                --right;
            }
        }

        return result;
    }
};
