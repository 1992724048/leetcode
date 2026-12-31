#include <cstddef>
#include <cstdint>
#include <unordered_map>
#include <utility>
#include <vector>

class Solution {
public:
    auto checkSubarraySum(std::vector<int>& nums, int k) -> bool {  // NOLINT(readability-convert-member-functions-to-static,readability-non-const-parameter,readability-identifier-length): LeetCode template requires a non-static member function with parameter name k
        std::unordered_map<std::int64_t, int> earliest_index;
        earliest_index.reserve(nums.size() + 1);
        earliest_index.emplace(0, -1);

        std::int64_t remainder = 0;
        for (int index = 0; std::cmp_less(index, nums.size()); ++index) {
            remainder = (remainder + nums.at(static_cast<std::size_t>(index))) % k;
            const auto found = earliest_index.find(remainder);
            if (found == earliest_index.end()) {
                earliest_index.emplace(remainder, index);
                continue;
            }
            if (index - found->second >= 2) {
                return true;
            }
        }

        return false;
    }
};
