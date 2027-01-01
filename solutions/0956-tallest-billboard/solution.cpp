#include <algorithm>
#include <numeric>
#include <utility>
#include <vector>

class Solution {
public:
    auto tallestBillboard(std::vector<int>& rods) -> int {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        const int total_length = std::accumulate(rods.begin(), rods.end(), 0);
        std::vector<int> best_short(total_length + 1, -1);
        best_short[0] = 0;
        int reachable_diff = 0;

        for (const int rod : rods) {
            std::vector<int> next_short = best_short;
            for (int diff = 0; diff <= reachable_diff; ++diff) {
                if (best_short[diff] < 0) {
                    continue;
                }
                next_short[diff + rod] = std::max(next_short[diff + rod], best_short[diff]);
                if (diff >= rod) {
                    next_short[diff - rod] = std::max(next_short[diff - rod], best_short[diff] + rod);
                } else {
                    next_short[rod - diff] = std::max(next_short[rod - diff], best_short[diff] + diff);
                }
            }
            reachable_diff += rod;
            best_short = std::move(next_short);
        }

        return best_short[0];
    }
};
