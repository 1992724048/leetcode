#include <cstddef>
#include <vector>

class Solution {
public:
    auto countTriplets(std::vector<int>& nums) -> int {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        constexpr std::size_t bit_count = 16;
        constexpr std::size_t mask_count = std::size_t{1} << bit_count;
        constexpr std::size_t full_mask = mask_count - 1;

        std::vector<int> pair_count(mask_count, 0);
        const std::size_t count = nums.size();
        for (std::size_t i = 0; i < count; ++i) {
            for (std::size_t j = 0; j < count; ++j) {
                const std::size_t pair_mask = static_cast<std::size_t>(nums[i]) & static_cast<std::size_t>(nums[j]);
                ++pair_count[pair_mask];
            }
        }

        std::vector<int> subset_count(mask_count, 0);
        for (const int value : nums) {
            ++subset_count[static_cast<std::size_t>(value)];
        }

        for (std::size_t bit = 0; bit < bit_count; ++bit) {
            const std::size_t flag = std::size_t{1} << bit;
            for (std::size_t mask = 0; mask < mask_count; ++mask) {
                if ((mask & flag) != 0) {
                    subset_count[mask] += subset_count[mask ^ flag];
                }
            }
        }

        long long total = 0;
        for (std::size_t mask = 0; mask < mask_count; ++mask) {
            const int pairs = pair_count[mask];
            if (pairs != 0) {
                total += static_cast<long long>(pairs) * subset_count[full_mask ^ mask];
            }
        }

        return static_cast<int>(total);
    }
};
