#include <algorithm>
#include <cstddef>
#include <limits>
#include <vector>

class Solution {
public:
    auto maxProfit(int k, std::vector<int>& prices) -> int {  // NOLINT(readability-convert-member-functions-to-static,readability-identifier-length): LeetCode template requires a non-static member function and parameter name k
        const int days = static_cast<int>(prices.size());
        const int transaction_limit = std::min(k, days / 2);
        const int negative_infinity = std::numeric_limits<int>::lowest() / 2;

        std::vector<int> holding(static_cast<std::size_t>(transaction_limit) + 1, negative_infinity);
        std::vector<int> profit(static_cast<std::size_t>(transaction_limit) + 1, 0);

        for (const int price : prices) {
            for (int count = 1; count <= transaction_limit; ++count) {
                const auto slot = static_cast<std::size_t>(count);
                holding[slot] = std::max(holding[slot], profit[slot - 1] - price);
                profit[slot] = std::max(profit[slot], holding[slot] + price);
            }
        }

        return *std::ranges::max_element(profit);
    }
};
