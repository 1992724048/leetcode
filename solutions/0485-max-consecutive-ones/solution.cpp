#include <algorithm>
#include <vector>

class Solution {
public:
    auto findMaxConsecutiveOnes(std::vector<int>& nums) -> int {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        int best = 0;
        int current = 0;

        for (const int value : nums) {
            if (value == 1) {
                ++current;
                best = std::max(best, current);
            } else {
                current = 0;
            }
        }

        return best;
    }
};
