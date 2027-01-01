#include <vector>

class Solution {
public:
    auto prefixesDivBy5(std::vector<int>& nums) -> std::vector<bool> {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        constexpr int divisor = 5;

        std::vector<bool> flags;
        flags.reserve(nums.size());
        int remainder = 0;
        for (const int bit : nums) {
            remainder = ((remainder * 2) + bit) % divisor;
            flags.push_back(remainder == 0);
        }

        return flags;
    }
};
