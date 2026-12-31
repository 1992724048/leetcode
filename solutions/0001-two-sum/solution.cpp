#include <cstddef>
#include <unordered_map>
#include <vector>

class Solution {
public:
    auto twoSum(std::vector<int>& nums, int target) -> std::vector<int> {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        std::unordered_map<int, int> value_to_index;
        value_to_index.reserve(nums.size());

        for (std::size_t index = 0; index < nums.size(); ++index) {
            const int complement = target - nums[index];
            const auto match = value_to_index.find(complement);
            if (match != value_to_index.end()) {
                return {match->second, static_cast<int>(index)};
            }

            value_to_index.emplace(nums[index], static_cast<int>(index));
        }

        return {};
    }
};
