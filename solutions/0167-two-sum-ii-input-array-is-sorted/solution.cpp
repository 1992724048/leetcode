#include <cstddef>
#include <vector>

class Solution {
public:
    auto twoSum(std::vector<int>& numbers, int target) -> std::vector<int> {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        std::size_t left = 0;
        std::size_t right = numbers.size() - 1;

        while (left < right) {
            const int sum = numbers[left] + numbers[right];
            if (sum == target) {
                return {static_cast<int>(left) + 1, static_cast<int>(right) + 1};
            }

            if (sum < target) {
                ++left;
            } else {
                --right;
            }
        }

        return {};
    }
};
