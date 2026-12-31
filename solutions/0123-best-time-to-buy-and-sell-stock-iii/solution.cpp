#include <algorithm>
#include <limits>
#include <vector>

class Solution {
public:
    auto maxProfit(std::vector<int>& prices) -> int {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        const int unreachable = std::numeric_limits<int>::lowest() / 2;
        int holding_after_first_buy = unreachable;
        int cash_after_first_sell = 0;
        int holding_after_second_buy = unreachable;
        int cash_after_second_sell = 0;

        for (const int price : prices) {
            holding_after_first_buy = std::max(holding_after_first_buy, -price);
            cash_after_first_sell = std::max(cash_after_first_sell, holding_after_first_buy + price);
            holding_after_second_buy = std::max(holding_after_second_buy, cash_after_first_sell - price);
            cash_after_second_sell = std::max(cash_after_second_sell, holding_after_second_buy + price);
        }

        return cash_after_second_sell;
    }
};
