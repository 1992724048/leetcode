#include <cstddef>
#include <unordered_map>
#include <vector>

class Solution {
public:
    auto topKFrequent(std::vector<int>& nums, int k) -> std::vector<int> {  // NOLINT(readability-convert-member-functions-to-static,readability-identifier-length): LeetCode template fixes the non-static member signature and parameter name
        std::unordered_map<int, int> frequencies;
        frequencies.reserve(nums.size());
        for (const int value : nums) {
            ++frequencies[value];
        }

        std::vector<std::vector<int>> buckets(nums.size() + 1);
        for (const auto& [value, count] : frequencies) {
            buckets[static_cast<std::size_t>(count)].push_back(value);
        }

        const auto required = static_cast<std::size_t>(k);
        std::vector<int> result;
        result.reserve(required);
        for (std::size_t count = buckets.size(); count > 0 && result.size() < required; --count) {
            for (const int value : buckets[count - 1]) {
                result.push_back(value);
                if (result.size() == required) {
                    break;
                }
            }
        }

        return result;
    }
};
