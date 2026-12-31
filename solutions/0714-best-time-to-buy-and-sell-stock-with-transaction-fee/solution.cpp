#include <algorithm>
#include <cstddef>
#include <vector>

class Solution {
public:
    auto maxProfit(std::vector<int>& prices, int fee) -> int {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        int holding = -prices[0];
        int cash = 0;

        for (std::size_t day = 1; day < prices.size(); ++day) {
            const int next_cash = std::max(cash, holding + prices[day] - fee);
            const int next_holding = std::max(holding, cash - prices[day]);
            cash = next_cash;
            holding = next_holding;
        }

        return cash;
    }
};
