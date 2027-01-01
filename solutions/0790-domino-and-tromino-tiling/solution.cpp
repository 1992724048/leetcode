#include <cstdint>

class Solution {
public:
    auto numTilings(int n) -> int {  // NOLINT(readability-convert-member-functions-to-static,readability-identifier-length): LeetCode template fixes the non-static member signature and parameter name n
        constexpr std::int64_t modulus = 1'000'000'007;
        constexpr int smallest_full_width = 2;

        if (n == 1) {
            return 1;
        }
        if (n <= smallest_full_width) {
            return smallest_full_width;
        }

        std::int64_t oldest = 1;
        std::int64_t previous = 1;
        std::int64_t recent = smallest_full_width;
        for (int width = 3; width <= n; ++width) {
            const std::int64_t next = ((2 * recent) + oldest) % modulus;
            oldest = previous;
            previous = recent;
            recent = next;
        }

        return static_cast<int>(recent);
    }
};
