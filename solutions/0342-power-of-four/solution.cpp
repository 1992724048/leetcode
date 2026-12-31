#include <cstdint>

class Solution {
public:
    auto isPowerOfFour(int n) -> bool {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        if (n <= 0) {
            return false;
        }

        const auto value = static_cast<std::uint32_t>(n);
        constexpr std::uint32_t even_bit_mask = 0x55555555U;
        return (value & (value - 1)) == 0 && (value & even_bit_mask) != 0;
    }
};
