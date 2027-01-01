#include <algorithm>
#include <cstddef>
#include <vector>

namespace {

constexpr int kModulus = 1000000007;

}  // namespace

class Solution {
public:
    auto profitableSchemes(int n, int minProfit, std::vector<int>& group, std::vector<int>& profit) -> int {  // NOLINT(readability-convert-member-functions-to-static, readability-identifier-length, bugprone-easily-swappable-parameters): LeetCode template fixes the non-static member signature and parameter names
        const auto member_limit = static_cast<std::size_t>(n);
        const auto profit_target = static_cast<std::size_t>(minProfit);
        std::vector<std::vector<int>> ways(member_limit + 1, std::vector<int>(profit_target + 1, 0));
        ways[0][0] = 1;

        for (std::size_t crime = 0; crime < group.size(); ++crime) {
            const auto members_needed = static_cast<std::size_t>(group[crime]);
            if (members_needed > member_limit) {
                continue;
            }

            const auto crime_profit = static_cast<std::size_t>(profit[crime]);
            for (std::size_t remaining = member_limit - members_needed + 1; remaining-- > 0;) {
                for (std::size_t gained = 0; gained <= profit_target; ++gained) {
                    const int schemes = ways[remaining][gained];
                    if (schemes == 0) {
                        continue;
                    }

                    const std::size_t next_profit = std::min(profit_target, gained + crime_profit);
                    const int updated = ways[remaining + members_needed][next_profit] + schemes;
                    ways[remaining + members_needed][next_profit] = updated % kModulus;
                }
            }
        }

        int total = 0;
        for (std::size_t used = 0; used <= member_limit; ++used) {
            total = (total + ways[used][profit_target]) % kModulus;
        }

        return total;
    }
};
