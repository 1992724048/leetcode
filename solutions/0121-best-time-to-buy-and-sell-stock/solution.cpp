#include <algorithm>
#include <limits>
#include <vector>

class Solution {
public:
    auto maxProfit(std::vector<int>& prices) -> int {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        int lowest_price = std::numeric_limits<int>::max();
        int best_profit = 0;

        for (const int price : prices) {
            lowest_price = std::min(lowest_price, price);
            best_profit = std::max(best_profit, price - lowest_price);
        }

        return best_profit;
    }
};
