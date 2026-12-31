#include <algorithm>
#include <unordered_set>
#include <vector>

class Solution {
public:
    auto longestConsecutive(std::vector<int>& nums) -> int {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        const std::unordered_set<long long> values(nums.begin(), nums.end());
        int longest = 0;

        for (const long long value : values) {
            if (values.contains(value - 1)) {
                continue;
            }

            int length = 0;
            while (values.contains(value + length)) {
                ++length;
            }

            longest = std::max(longest, length);
        }

        return longest;
    }
};
