#include <cstddef>
#include <cstdint>
#include <vector>

class Solution {
public:
    auto minPatches(std::vector<int>& nums, int n) -> int {  // NOLINT(readability-convert-member-functions-to-static, readability-identifier-length): LeetCode template fixes the non-static member signature and parameter name
        std::int64_t missing = 1;
        const std::int64_t limit = n;
        std::size_t index = 0;
        int patches = 0;

        while (missing <= limit) {
            if (index < nums.size() && static_cast<std::int64_t>(nums[index]) <= missing) {
                missing += static_cast<std::int64_t>(nums[index]);
                ++index;
            } else {
                missing += missing;
                ++patches;
            }
        }

        return patches;
    }
};
