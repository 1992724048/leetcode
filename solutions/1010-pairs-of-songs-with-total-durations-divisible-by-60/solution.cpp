#include <cstddef>
#include <cstdint>
#include <vector>

class Solution {
public:
    auto numPairsDivisibleBy60(std::vector<int>& time) -> int {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        constexpr int kDivisor = 60;
        std::vector<std::int64_t> remainder_counts(static_cast<std::size_t>(kDivisor), 0);
        std::int64_t pair_count = 0;

        for (const int duration : time) {
            const int remainder = duration % kDivisor;
            const int complement = (kDivisor - remainder) % kDivisor;
            pair_count += remainder_counts[static_cast<std::size_t>(complement)];
            ++remainder_counts[static_cast<std::size_t>(remainder)];
        }

        return static_cast<int>(pair_count);
    }
};
