#include <cstddef>
#include <vector>

class Solution {
public:
    auto combinationSum4(std::vector<int>& nums, int target) -> int {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        const auto target_index = static_cast<std::size_t>(target);
        std::vector<unsigned long long> ways(target_index + 1, 0);
        ways[0] = 1;

        for (std::size_t sum = 1; sum <= target_index; ++sum) {
            for (const int value : nums) {
                const auto step = static_cast<std::size_t>(value);
                if (step <= sum) {
                    ways[sum] += ways[sum - step];
                }
            }
        }

        return static_cast<int>(ways[target_index]);
    }
};
