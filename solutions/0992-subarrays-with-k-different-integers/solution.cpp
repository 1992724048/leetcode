#include <cstddef>
#include <unordered_map>
#include <vector>

namespace {

auto count_at_most(const std::vector<int>& nums, int limit) -> long long {
    if (limit <= 0) {
        return 0;
    }

    std::unordered_map<int, int> frequencies;
    frequencies.reserve(nums.size() + 1);

    long long total = 0;
    std::size_t left = 0;
    for (std::size_t right = 0; right < nums.size(); ++right) {
        ++frequencies[nums[right]];
        while (frequencies.size() > static_cast<std::size_t>(limit)) {
            const auto left_entry = frequencies.find(nums[left]);
            --left_entry->second;
            if (left_entry->second == 0) {
                frequencies.erase(left_entry);
            }
            ++left;
        }
        total += static_cast<long long>(right - left + 1);
    }

    return total;
}

}  // namespace

class Solution {
public:
    auto subarraysWithKDistinct(std::vector<int>& nums, int k) -> int {  // NOLINT(readability-convert-member-functions-to-static,readability-identifier-length): LeetCode template requires a non-static member function and fixes the parameter name
        const long long exact = count_at_most(nums, k) - count_at_most(nums, k - 1);
        return static_cast<int>(exact);
    }
};
