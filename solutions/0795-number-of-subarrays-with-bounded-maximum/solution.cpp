#include <cstdint>
#include <vector>

namespace {

constexpr auto count_subarrays_with_max_at_most(const std::vector<int>& nums, const int bound) -> std::int64_t {
    std::int64_t total = 0;
    std::int64_t run = 0;
    for (const int value : nums) {
        if (value <= bound) {
            ++run;
        } else {
            run = 0;
        }
        total += run;
    }
    return total;
}

}  // namespace

class Solution {
public:
    auto numSubarrayBoundedMax(std::vector<int>& nums, int left, int right) -> int {  // NOLINT(readability-convert-member-functions-to-static,performance-unnecessary-value-param,bugprone-easily-swappable-parameters): LeetCode template fixes the non-static member signature and parameter list
        const std::int64_t result = count_subarrays_with_max_at_most(nums, right) - count_subarrays_with_max_at_most(nums, left - 1);
        return static_cast<int>(result);
    }
};
