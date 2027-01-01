#include <algorithm>
#include <cstddef>
#include <vector>

class Solution {
public:
    auto maxSatisfied(std::vector<int>& customers, std::vector<int>& grumpy, int minutes) -> int {  // NOLINT(readability-convert-member-functions-to-static,bugprone-easily-swappable-parameters): LeetCode template fixes the non-static member signature and parameter order
        const auto window = static_cast<std::size_t>(minutes);
        int always_satisfied = 0;
        int window_extra = 0;
        for (std::size_t index = 0; index < customers.size(); ++index) {
            if (grumpy[index] == 0) {
                always_satisfied += customers[index];
            } else if (index < window) {
                window_extra += customers[index];
            }
        }

        int best_extra = window_extra;
        for (std::size_t index = window; index < customers.size(); ++index) {
            if (grumpy[index - window] == 1) {
                window_extra -= customers[index - window];
            }
            if (grumpy[index] == 1) {
                window_extra += customers[index];
            }
            best_extra = std::max(best_extra, window_extra);
        }

        return always_satisfied + best_extra;
    }
};
