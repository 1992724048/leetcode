#include <cstddef>
#include <cstdint>
#include <set>
#include <vector>

class Solution {
public:
    auto containsNearbyAlmostDuplicate(std::vector<int>& nums, int indexDiff, int valueDiff) -> bool {  // NOLINT(readability-convert-member-functions-to-static, bugprone-easily-swappable-parameters): LeetCode template fixes the non-static member signature and parameter names
        const auto window_limit = static_cast<std::size_t>(indexDiff);
        const auto max_value_gap = static_cast<std::int64_t>(valueDiff);

        std::multiset<std::int64_t> window;

        for (std::size_t index = 0; index < nums.size(); ++index) {
            const auto value = static_cast<std::int64_t>(nums[index]);
            const auto candidate = window.lower_bound(value - max_value_gap);
            if (candidate != window.end() && *candidate <= value + max_value_gap) {
                return true;
            }

            window.insert(value);

            if (index >= window_limit) {
                const auto expired = window.find(static_cast<std::int64_t>(nums[index - window_limit]));
                if (expired != window.end()) {
                    window.erase(expired);
                }
            }
        }

        return false;
    }
};
