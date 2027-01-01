#include <algorithm>
#include <bitset>
#include <cstddef>
#include <cstdint>
#include <vector>

namespace {

constexpr std::size_t max_total_sum = 300000;
using SumSet = std::bitset<max_total_sum + 1>;

}  // namespace

class Solution {
public:
    auto splitArraySameAverage(std::vector<int>& nums) -> bool {  // NOLINT(readability-convert-member-functions-to-static,performance-unnecessary-value-param): LeetCode template fixes the non-static member signature and parameter type
        const std::size_t length = nums.size();
        if (length < 2) {
            return false;
        }

        int total = 0;
        for (const int value : nums) {
            total += value;
        }

        const std::size_t max_subset_size = length / 2;
        std::vector<SumSet> reachable(max_subset_size + 1);
        reachable[0].set(0);
        std::size_t processed = 0;
        for (const int value : nums) {
            const std::size_t upper = std::min(processed, max_subset_size - 1);
            for (std::size_t size = upper + 1; size > 0; --size) {
                reachable[size] |= reachable[size - 1] << value;
            }
            ++processed;
        }

        for (std::size_t size = 1; size <= max_subset_size; ++size) {
            const std::int64_t scaled = static_cast<std::int64_t>(total) * static_cast<std::int64_t>(size);
            const auto divisor = static_cast<std::int64_t>(length);
            if (scaled % divisor != 0) {
                continue;
            }

            const auto target = static_cast<std::size_t>(scaled / divisor);
            if (reachable[size].test(target)) {
                return true;
            }
        }

        return false;
    }
};
