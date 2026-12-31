#include <vector>

class Solution {
public:
    auto majorityElement(std::vector<int>& nums) -> int {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        int candidate = nums.front();
        int balance = 0;

        for (const int value : nums) {
            if (balance == 0) {
                candidate = value;
            }

            if (value == candidate) {
                ++balance;
            } else {
                --balance;
            }
        }

        return candidate;
    }
};
