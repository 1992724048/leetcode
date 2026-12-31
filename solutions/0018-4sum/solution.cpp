#include <algorithm>
#include <array>
#include <cstddef>
#include <cstdint>
#include <span>
#include <vector>

namespace {

auto search_pairs(std::span<const int> window, std::int64_t pair_target, std::vector<std::array<int, 2>>& pairs) -> void {
    if (window.size() < 2) {
        return;
    }

    std::size_t left = 0;
    std::size_t right = window.size() - 1;

    while (left < right) {
        const std::int64_t sum = static_cast<std::int64_t>(window[left]) + window[right];
        if (sum < pair_target) {
            ++left;
        } else if (sum > pair_target) {
            --right;
        } else {
            pairs.push_back({window[left], window[right]});

            while (left < right && window[left] == window[left + 1]) {
                ++left;
            }

            while (left < right && window[right] == window[right - 1]) {
                --right;
            }

            ++left;
            --right;
        }
    }
}

}  // namespace

class Solution {
public:
    auto fourSum(std::vector<int>& nums, int target) -> std::vector<std::vector<int>> {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        std::ranges::sort(nums);

        const std::size_t count = nums.size();
        const std::int64_t target_sum = target;
        const std::span<const int> values{nums};
        std::vector<std::vector<int>> quadruplets;
        std::vector<std::array<int, 2>> pairs;

        for (std::size_t first = 0; first + 3 < count; ++first) {
            if (first > 0 && nums[first] == nums[first - 1]) {
                continue;
            }

            for (std::size_t second = first + 1; second + 2 < count; ++second) {
                if (second > first + 1 && nums[second] == nums[second - 1]) {
                    continue;
                }

                pairs.clear();
                const std::int64_t pair_target = target_sum - nums[first] - nums[second];
                search_pairs(values.subspan(second + 1), pair_target, pairs);

                for (const auto& [left_value, right_value] : pairs) {
                    quadruplets.push_back({nums[first], nums[second], left_value, right_value});
                }
            }
        }

        return quadruplets;
    }
};
