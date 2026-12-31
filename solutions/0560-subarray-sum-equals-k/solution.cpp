#include <unordered_map>
#include <vector>

class Solution {
public:
    auto subarraySum(std::vector<int>& nums, int k) -> int {  // NOLINT(readability-convert-member-functions-to-static,readability-identifier-length): LeetCode template requires a non-static member function and parameter name k
        std::unordered_map<int, int> prefix_counts;
        prefix_counts.reserve(nums.size() + 1);
        prefix_counts.emplace(0, 1);

        int running_sum = 0;
        int total = 0;
        for (const int value : nums) {
            running_sum += value;
            const auto matched = prefix_counts.find(running_sum - k);
            if (matched != prefix_counts.end()) {
                total += matched->second;
            }
            ++prefix_counts[running_sum];
        }

        return total;
    }
};
