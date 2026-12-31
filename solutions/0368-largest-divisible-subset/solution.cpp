#include <algorithm>
#include <cstddef>
#include <vector>

class Solution {
public:
    auto largestDivisibleSubset(std::vector<int>& nums) -> std::vector<int> {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        std::ranges::sort(nums);
        const std::size_t count = nums.size();
        std::vector<int> lengths(count, 1);
        std::vector<std::size_t> parents(count, count);

        std::size_t best_end = 0;
        for (std::size_t current = 0; current < count; ++current) {
            for (std::size_t previous = 0; previous < current; ++previous) {
                const bool divisible = nums[current] % nums[previous] == 0;
                if (divisible && lengths[previous] + 1 > lengths[current]) {
                    lengths[current] = lengths[previous] + 1;
                    parents[current] = previous;
                }
            }

            if (lengths[current] > lengths[best_end]) {
                best_end = current;
            }
        }

        std::vector<int> result;
        for (std::size_t index = best_end; index != count; index = parents[index]) {
            result.push_back(nums[index]);
        }

        std::ranges::reverse(result);
        return result;
    }
};
