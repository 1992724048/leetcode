#include <cstdint>
#include <vector>

class Solution {
public:
    auto singleNumber(std::vector<int>& nums) -> std::vector<int> {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template fixes the non-static member signature
        std::uint32_t combined = 0;
        for (const int value : nums) {
            combined ^= static_cast<std::uint32_t>(value);
        }

        const std::uint32_t distinguishing_bit = combined & (~combined + 1U);
        std::uint32_t first = 0;
        std::uint32_t second = 0;

        for (const int value : nums) {
            const auto bits = static_cast<std::uint32_t>(value);
            if ((bits & distinguishing_bit) != 0) {
                first ^= bits;
            } else {
                second ^= bits;
            }
        }

        return {static_cast<int>(first), static_cast<int>(second)};
    }
};
