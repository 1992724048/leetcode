#include <vector>

class Solution {
public:
    auto totalHammingDistance(std::vector<int>& nums) -> int {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        constexpr int bit_width = 30;
        int total = 0;
        const int count = static_cast<int>(nums.size());

        for (int bit = 0; bit < bit_width; ++bit) {
            int ones = 0;
            for (const int value : nums) {
                ones += static_cast<int>((static_cast<unsigned int>(value) >> bit) & 1U);
            }

            total += ones * (count - ones);
        }

        return total;
    }
};
