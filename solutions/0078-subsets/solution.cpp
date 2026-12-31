#include <cstddef>
#include <utility>
#include <vector>

class Solution {
public:
    auto subsets(std::vector<int>& nums) -> std::vector<std::vector<int>> {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        const std::size_t element_count = nums.size();
        const std::size_t subset_total = std::size_t{1} << element_count;

        std::vector<std::vector<int>> results;
        results.reserve(subset_total);

        for (std::size_t mask = 0; mask < subset_total; ++mask) {
            std::vector<int> subset;
            for (std::size_t index = 0; index < element_count; ++index) {
                if (((mask >> index) & std::size_t{1}) != 0) {
                    subset.push_back(nums[index]);
                }
            }

            results.push_back(std::move(subset));
        }

        return results;
    }
};
