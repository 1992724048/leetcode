#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <vector>

class Solution {
public:
    auto change(int amount, std::vector<int>& coins) -> int {  // NOLINT(readability-convert-member-functions-to-static,readability-non-const-parameter): LeetCode template requires a non-static member function taking a mutable vector by reference
        const auto target = static_cast<std::size_t>(amount);
        std::vector<int> ways(target + 1, 0);
        ways[0] = 1;
        constexpr std::int64_t max_ways = std::numeric_limits<int>::max();

        for (const int coin : coins) {
            const auto denomination = static_cast<std::size_t>(coin);
            for (std::size_t value = denomination; value <= target; ++value) {
                const std::int64_t candidates =
                    static_cast<std::int64_t>(ways[value]) + ways[value - denomination];
                ways[value] = static_cast<int>(std::min(candidates, max_ways));
            }
        }

        return ways[target];
    }
};
