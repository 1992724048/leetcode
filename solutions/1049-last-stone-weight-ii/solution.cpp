#include <bitset>
#include <cstddef>
#include <vector>

namespace {

constexpr std::size_t max_stone_count = 30;
constexpr std::size_t max_stone_value = 100;
constexpr std::size_t max_stone_total = max_stone_count * max_stone_value;

}  // namespace

class Solution {
public:
    auto lastStoneWeightII(std::vector<int>& stones) -> int {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        std::bitset<max_stone_total + 1> reachable;
        reachable[0] = true;

        int total_weight = 0;
        for (const int stone : stones) {
            total_weight += stone;
            reachable |= reachable << stone;
        }

        for (int half = total_weight / 2; half >= 0; --half) {
            if (reachable[static_cast<std::size_t>(half)]) {
                return total_weight - (2 * half);
            }
        }

        return total_weight;
    }
};
