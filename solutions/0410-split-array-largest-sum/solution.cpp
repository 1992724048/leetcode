#include <algorithm>
#include <cstdint>
#include <numeric>
#include <vector>

class Solution {
public:
    auto splitArray(std::vector<int>& nums, int part_count) -> int {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template fixes the non-static member signature
        const auto largest = static_cast<std::int64_t>(*std::ranges::max_element(nums));
        const auto total = std::accumulate(nums.begin(), nums.end(), std::int64_t{0});
        const auto can_split = [part_count](const std::vector<int>& values, std::int64_t limit) -> bool {
            int used_parts = 1;
            std::int64_t current_sum = 0;
            for (const int value : values) {
                if (current_sum + value > limit) {
                    ++used_parts;
                    current_sum = 0;
                }
                current_sum += value;
            }

            return used_parts <= part_count;
        };

        auto low = largest;
        auto high = total;
        while (low < high) {
            const auto middle = low + ((high - low) / 2);
            if (can_split(nums, middle)) {
                high = middle;
            } else {
                low = middle + 1;
            }
        }

        return static_cast<int>(low);
    }
};
