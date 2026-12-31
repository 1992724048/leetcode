#include <bit>
#include <cstdint>
#include <limits>

class Solution {
public:
    auto reverseBits(int n) -> int {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        constexpr int bit_width = std::numeric_limits<std::uint32_t>::digits;

        auto remaining = static_cast<std::uint32_t>(n);
        std::uint32_t reversed = 0;

        for (int bit = 0; bit < bit_width; ++bit) {
            reversed = (reversed << 1) | (remaining & 1U);
            remaining >>= 1;
        }

        return std::bit_cast<int>(reversed);
    }
};
