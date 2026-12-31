#include <algorithm>
#include <cstddef>
#include <vector>

class Solution {
public:
    auto arrayNesting(std::vector<int>& nums) -> int {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        std::vector<bool> visited(nums.size(), false);
        int longest = 0;

        for (std::size_t index = 0; index < nums.size(); ++index) {
            if (visited.at(index)) {
                continue;
            }

            int cycle_length = 0;
            std::size_t current = index;
            while (!visited.at(current)) {
                visited.at(current) = true;
                current = static_cast<std::size_t>(nums.at(current));
                ++cycle_length;
            }

            longest = std::max(longest, cycle_length);
        }

        return longest;
    }
};
