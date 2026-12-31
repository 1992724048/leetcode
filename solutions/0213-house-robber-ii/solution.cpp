#include <algorithm>
#include <cstddef>
#include <span>
#include <vector>

namespace {

auto rob_line(std::span<const int> amounts) -> int {
    int previous_two = 0;
    int previous_one = 0;
    for (const int amount : amounts) {
        const int best_here = std::max(previous_one, previous_two + amount);
        previous_two = previous_one;
        previous_one = best_here;
    }

    return previous_one;
}

}  // namespace

class Solution {
public:
    auto rob(std::vector<int>& nums) -> int {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        if (nums.size() == 1) {
            return nums[0];
        }

        const std::span<const int> houses(nums);
        const int skip_last = rob_line(houses.first(houses.size() - 1));
        const int skip_first = rob_line(houses.subspan(1));
        return std::max(skip_last, skip_first);
    }
};
