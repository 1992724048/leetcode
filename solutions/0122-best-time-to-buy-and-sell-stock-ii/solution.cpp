#include <algorithm>
#include <cstddef>
#include <vector>

class Solution {
public:
    auto maxProfit(std::vector<int>& prices) -> int {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        int total_profit = 0;

        for (std::size_t day = 1; day < prices.size(); ++day) {
            total_profit += std::max(0, prices[day] - prices[day - 1]);
        }

        return total_profit;
    }
};
