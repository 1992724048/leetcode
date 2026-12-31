#include <algorithm>
#include <cstddef>
#include <unordered_map>
#include <utility>
#include <vector>

class Solution {
public:
    auto findMaxLength(std::vector<int>& nums) -> int {  // NOLINT(readability-convert-member-functions-to-static,readability-non-const-parameter): LeetCode template requires a non-static member function taking a mutable vector by reference
        std::unordered_map<int, int> earliest_index;
        earliest_index.reserve((nums.size() * 2) + 1);
        earliest_index.emplace(0, -1);

        int balance = 0;
        int longest = 0;
        for (int index = 0; std::cmp_less(index, nums.size()); ++index) {
            balance += nums.at(static_cast<std::size_t>(index)) == 1 ? 1 : -1;
            const auto found = earliest_index.find(balance);
            if (found == earliest_index.end()) {
                earliest_index.emplace(balance, index);
                continue;
            }
            longest = std::max(longest, index - found->second);
        }

        return longest;
    }
};
