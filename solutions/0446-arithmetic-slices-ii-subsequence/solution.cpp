#include <cstddef>
#include <cstdint>
#include <unordered_map>
#include <vector>

class Solution {
public:
    auto numberOfArithmeticSlices(std::vector<int>& nums) -> int {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        const std::size_t count = nums.size();
        std::vector<std::unordered_map<std::int64_t, std::int64_t>> diff_counts(count);
        std::int64_t total = 0;

        for (std::size_t current = 0; current < count; ++current) {
            diff_counts.at(current).reserve(current * 2);
            for (std::size_t previous = 0; previous < current; ++previous) {
                const auto difference = static_cast<std::int64_t>(nums.at(current)) - static_cast<std::int64_t>(nums.at(previous));
                const auto found = diff_counts.at(previous).find(difference);
                const std::int64_t extended = (found != diff_counts.at(previous).end()) ? found->second : 0;

                total += extended;
                diff_counts.at(current)[difference] += extended + 1;
            }
        }

        return static_cast<int>(total);
    }
};
