#include <cstdint>

class Solution {
public:
    auto preimageSizeFZF(int k) -> int {  // NOLINT(readability-convert-member-functions-to-static,readability-identifier-length): LeetCode template fixes the non-static member signature and parameter name k
        constexpr std::int64_t factor = 5;
        constexpr std::int64_t matching_values = 5;

        const auto zero_count = [](const std::int64_t value) -> std::int64_t {
            std::int64_t remaining = value;
            std::int64_t zeros = 0;
            while (remaining > 0) {
                remaining /= factor;
                zeros += remaining;
            }
            return zeros;
        };

        const std::int64_t target = k;
        std::int64_t low = 0;
        std::int64_t high = factor * (target + 1);
        while (low < high) {
            const std::int64_t middle = low + ((high - low) / 2);
            if (zero_count(middle) >= target) {
                high = middle;
            } else {
                low = middle + 1;
            }
        }

        return zero_count(low) == target ? static_cast<int>(matching_values) : 0;
    }
};
