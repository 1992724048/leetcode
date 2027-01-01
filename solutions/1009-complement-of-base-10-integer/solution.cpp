#include <cstdint>

class Solution {
public:
    auto bitwiseComplement(int n) -> int {  // NOLINT(readability-convert-member-functions-to-static,readability-identifier-length): LeetCode template requires a non-static member function and fixes the parameter name
        if (n == 0) {
            return 1;
        }

        std::uint32_t mask = 0;
        for (auto remaining = static_cast<std::uint32_t>(n); remaining > 0; remaining >>= 1U) {
            mask = (mask << 1U) | 1U;
        }

        return static_cast<int>((~static_cast<std::uint32_t>(n)) & mask);
    }
};
