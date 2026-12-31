#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <vector>

class Solution {
public:
    auto findMaximumXOR(std::vector<int>& nums) -> int {  // NOLINT(readability-convert-member-functions-to-static,readability-non-const-parameter): LeetCode template requires a non-static member function taking a mutable vector by reference
        constexpr int highest_bit = 30;
        int best = 0;
        std::uint32_t prefix_mask = 0;
        std::vector<std::uint32_t> prefixes;
        prefixes.reserve(nums.size());

        for (int bit = highest_bit; bit >= 0; --bit) {
            prefix_mask |= std::uint32_t{1} << bit;
            prefixes.clear();
            for (const int value : nums) {
                prefixes.push_back(static_cast<std::uint32_t>(value) & prefix_mask);
            }

            std::ranges::sort(prefixes);
            const auto unique_range = std::ranges::unique(prefixes);
            prefixes.erase(unique_range.begin(), prefixes.end());

            const auto candidate = static_cast<std::uint32_t>(best) | (std::uint32_t{1} << bit);
            for (const auto prefix : prefixes) {
                if (std::ranges::binary_search(prefixes, prefix ^ candidate)) {
                    best = static_cast<int>(candidate);
                    break;
                }
            }
        }

        return best;
    }
};
