#include <cstddef>
#include <cstdint>
#include <vector>

class Solution {
public:
    auto canIWin(int max_choosable_integer, int desired_total) -> bool {  // NOLINT(bugprone-easily-swappable-parameters): LeetCode template fixes the (maxChoosableInteger, desiredTotal) parameter order
        if (desired_total <= 0) {
            return true;
        }

        const int pool_sum = max_choosable_integer * (max_choosable_integer + 1) / 2;
        if (pool_sum < desired_total) {
            return false;
        }

        pick_limit_ = max_choosable_integer;
        const std::size_t state_count = std::size_t{1} << static_cast<unsigned int>(max_choosable_integer);
        memo_.assign(state_count, static_cast<std::int8_t>(-1));
        return can_force_win(0U, desired_total);
    }

private:
    auto can_force_win(std::uint32_t used_mask, int remaining) -> bool {
        const std::int8_t cached = memo_[used_mask];
        if (cached != -1) {
            return cached == 1;
        }

        for (int pick = 1; pick <= pick_limit_; ++pick) {
            const std::uint32_t bit = 1U << static_cast<unsigned int>(pick - 1);
            if ((used_mask & bit) != 0) {
                continue;
            }

            if (pick >= remaining || !can_force_win(used_mask | bit, remaining - pick)) {
                memo_[used_mask] = static_cast<std::int8_t>(1);
                return true;
            }
        }

        memo_[used_mask] = static_cast<std::int8_t>(0);
        return false;
    }

    int pick_limit_ = 0;
    std::vector<std::int8_t> memo_;
};
