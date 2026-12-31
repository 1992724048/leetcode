#include <cstdint>

class Solution {
public:
    auto countDigitOne(int n) -> int {  // NOLINT(readability-convert-member-functions-to-static, readability-identifier-length): LeetCode template fixes the non-static member signature and parameter name
        constexpr std::int64_t base = 10;
        const std::int64_t limit = n;
        std::int64_t total = 0;

        for (std::int64_t factor = 1; factor <= limit; factor *= base) {
            const std::int64_t higher = limit / (factor * base);
            const std::int64_t current = (limit / factor) % base;
            const std::int64_t lower = limit % factor;

            if (current == 0) {
                total += higher * factor;
            } else if (current == 1) {
                total += (higher * factor) + lower + 1;
            } else {
                total += (higher + 1) * factor;
            }
        }

        return static_cast<int>(total);
    }
};
