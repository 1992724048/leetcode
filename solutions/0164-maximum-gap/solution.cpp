#include <algorithm>
#include <cstddef>
#include <limits>
#include <vector>

class Solution {
public:
    auto maximumGap(std::vector<int>& nums) -> int {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        const std::size_t count = nums.size();
        if (count < 2) {
            return 0;
        }

        const auto [min_iter, max_iter] = std::ranges::minmax_element(nums);
        const int min_value = *min_iter;
        const int max_value = *max_iter;
        if (min_value == max_value) {
            return 0;
        }

        const int span = max_value - min_value;
        const int bucket_width = std::max(1, (span + static_cast<int>(count) - 2) / static_cast<int>(count - 1));
        const std::size_t bucket_count = static_cast<std::size_t>(span / bucket_width) + 1;

        std::vector<int> bucket_minimums(bucket_count, std::numeric_limits<int>::max());
        std::vector<int> bucket_maximums(bucket_count, std::numeric_limits<int>::min());

        for (const int value : nums) {
            const auto bucket_index = static_cast<std::size_t>((value - min_value) / bucket_width);
            bucket_minimums[bucket_index] = std::min(bucket_minimums[bucket_index], value);
            bucket_maximums[bucket_index] = std::max(bucket_maximums[bucket_index], value);
        }

        int max_gap = 0;
        int previous_max = min_value;
        for (std::size_t index = 0; index < bucket_count; ++index) {
            if (bucket_minimums[index] == std::numeric_limits<int>::max()) {
                continue;
            }

            max_gap = std::max(max_gap, bucket_minimums[index] - previous_max);
            previous_max = bucket_maximums[index];
        }

        return max_gap;
    }
};
