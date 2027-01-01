#include <cstddef>
#include <vector>

class Solution {
public:
    auto subarraysDivByK(std::vector<int>& nums, int divisor) -> int {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        std::vector<int> remainder_count(static_cast<std::size_t>(divisor), 0);
        remainder_count[0] = 1;

        long long prefix = 0;
        int total = 0;
        for (const int value : nums) {
            prefix += value;
            const auto remainder = static_cast<std::size_t>(((prefix % divisor) + divisor) % divisor);
            total += remainder_count[remainder];
            ++remainder_count[remainder];
        }

        return total;
    }
};
