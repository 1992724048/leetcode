#include <algorithm>
#include <vector>

class Solution {
public:
    auto rob(std::vector<int>& nums) -> int {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        int best_without_previous = 0;
        int best_with_previous = 0;

        for (const int money : nums) {
            const int current_best = std::max(best_with_previous, best_without_previous + money);
            best_without_previous = best_with_previous;
            best_with_previous = current_best;
        }

        return best_with_previous;
    }
};
