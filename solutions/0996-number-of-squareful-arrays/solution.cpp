#include <algorithm>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <vector>

namespace {

auto is_perfect_square(std::int64_t value) -> bool {
    const auto root = static_cast<std::int64_t>(std::sqrt(static_cast<double>(value)));
    return root * root == value;
}

auto can_append(const std::vector<int>& nums, std::size_t used_mask, std::size_t last, std::size_t next) -> bool {  // NOLINT(bugprone-easily-swappable-parameters): the indices follow the permutation order last then next
    const std::size_t next_bit = static_cast<std::size_t>(1) << next;
    if ((used_mask & next_bit) != 0) {
        return false;
    }
    if (next > 0 && nums[next] == nums[next - 1] && (used_mask & (static_cast<std::size_t>(1) << (next - 1))) == 0) {
        return false;
    }

    const auto pair_sum = static_cast<std::int64_t>(nums[last]) + static_cast<std::int64_t>(nums[next]);
    return is_perfect_square(pair_sum);
}

}  // namespace

class Solution {
public:
    auto numSquarefulPerms(std::vector<int>& nums) -> int {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        std::ranges::sort(nums);

        const std::size_t element_count = nums.size();
        const std::size_t mask_count = static_cast<std::size_t>(1) << element_count;
        std::vector<std::vector<std::int64_t>> ways(mask_count, std::vector<std::int64_t>(element_count, 0));

        for (std::size_t index = 0; index < element_count; ++index) {
            if (index > 0 && nums[index] == nums[index - 1]) {
                continue;
            }
            ways[static_cast<std::size_t>(1) << index][index] = 1;
        }

        for (std::size_t used_mask = 1; used_mask < mask_count; ++used_mask) {
            for (std::size_t last = 0; last < element_count; ++last) {
                const std::int64_t current_ways = ways[used_mask][last];
                if (current_ways == 0) {
                    continue;
                }

                for (std::size_t next = 0; next < element_count; ++next) {
                    if (!can_append(nums, used_mask, last, next)) {
                        continue;
                    }
                    const std::size_t next_bit = static_cast<std::size_t>(1) << next;
                    ways[used_mask | next_bit][next] += current_ways;
                }
            }
        }

        const std::size_t full_mask = mask_count - 1;
        std::int64_t total = 0;
        for (std::size_t last = 0; last < element_count; ++last) {
            total += ways[full_mask][last];
        }

        return static_cast<int>(total);
    }
};
