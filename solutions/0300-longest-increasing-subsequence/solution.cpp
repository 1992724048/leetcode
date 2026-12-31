#include <algorithm>
#include <vector>

class Solution {
public:
    auto lengthOfLIS(std::vector<int>& nums) -> int {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        std::vector<int> smallest_tails;

        for (const int value : nums) {
            const auto position = std::ranges::lower_bound(smallest_tails, value);
            if (position == smallest_tails.end()) {
                smallest_tails.push_back(value);
            } else {
                *position = value;
            }
        }

        return static_cast<int>(smallest_tails.size());
    }
};
