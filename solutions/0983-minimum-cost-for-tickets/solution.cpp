#include <algorithm>
#include <cstddef>
#include <vector>

class Solution {
public:
    auto mincostTickets(std::vector<int>& days, std::vector<int>& costs) -> int {  // NOLINT(readability-convert-member-functions-to-static,bugprone-easily-swappable-parameters): LeetCode template requires a non-static member function with fixed parameter order
        constexpr int week_span = 7;
        constexpr int month_span = 30;

        const std::size_t count = days.size();
        std::vector<int> minimum_cost(count + 1, 0);

        for (std::size_t i = 1; i <= count; ++i) {
            const int current_day = days[i - 1];
            int best = minimum_cost[i - 1] + costs[0];

            std::size_t week_start = i - 1;
            while (week_start > 0 && current_day - days[week_start - 1] < week_span) {
                --week_start;
            }
            best = std::min(best, minimum_cost[week_start] + costs[1]);

            std::size_t month_start = i - 1;
            while (month_start > 0 && current_day - days[month_start - 1] < month_span) {
                --month_start;
            }
            best = std::min(best, minimum_cost[month_start] + costs[2]);

            minimum_cost[i] = best;
        }

        return minimum_cost[count];
    }
};
