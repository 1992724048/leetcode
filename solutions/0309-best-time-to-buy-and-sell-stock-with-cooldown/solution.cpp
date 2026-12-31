#include <algorithm>
#include <cstddef>
#include <limits>
#include <vector>

class Solution {
public:
    auto maxProfit(std::vector<int>& prices) -> int {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        const long long negative_infinity = std::numeric_limits<long long>::lowest() / 2;
        long long held = -static_cast<long long>(prices.front());
        long long free_profit = 0;
        long long just_sold = negative_infinity;

        for (std::size_t index = 1; index < prices.size(); ++index) {
            const long long price = prices[index];
            const long long next_held = std::max(held, free_profit - price);
            const long long next_just_sold = held + price;
            const long long next_free = std::max(free_profit, just_sold);

            held = next_held;
            just_sold = next_just_sold;
            free_profit = next_free;
        }

        return static_cast<int>(std::max(free_profit, just_sold));
    }
};
