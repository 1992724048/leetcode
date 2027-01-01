#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <vector>

class Solution {
public:
    auto sumSubseqWidths(std::vector<int>& nums) -> int {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template fixes the non-static member signature
        constexpr std::int64_t modulus = 1'000'000'007;

        std::ranges::sort(nums);
        const int count = static_cast<int>(nums.size());

        std::vector<std::int64_t> powers(static_cast<std::size_t>(count) + 1, 1);
        for (int i = 1; i <= count; ++i) {
            powers[static_cast<std::size_t>(i)] =
                powers[static_cast<std::size_t>(i - 1)] * 2 % modulus;
        }

        std::int64_t total = 0;
        for (int i = 0; i < count; ++i) {
            const std::int64_t coefficient =
                (powers[static_cast<std::size_t>(i)] - powers[static_cast<std::size_t>(count - 1 - i)] + modulus) % modulus;
            const std::int64_t weighted = static_cast<std::int64_t>(nums[static_cast<std::size_t>(i)]) * coefficient;
            total = (total + weighted) % modulus;
        }

        return static_cast<int>(total);
    }
};
