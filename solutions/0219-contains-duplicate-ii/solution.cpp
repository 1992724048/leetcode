#include <cstddef>
#include <unordered_set>
#include <vector>

class Solution {
public:
    auto containsNearbyDuplicate(std::vector<int>& nums, int k) -> bool {  // NOLINT(readability-convert-member-functions-to-static, readability-identifier-length): LeetCode template fixes the non-static member signature and parameter name
        const auto window_limit = static_cast<std::size_t>(k);
        std::unordered_set<int> window;
        window.reserve(window_limit + 1);

        for (std::size_t index = 0; index < nums.size(); ++index) {
            if (index > window_limit) {
                window.erase(nums[index - window_limit - 1]);
            }

            if (!window.insert(nums[index]).second) {
                return true;
            }
        }

        return false;
    }
};
