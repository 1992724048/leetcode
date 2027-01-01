#include <algorithm>
#include <bit>
#include <cstddef>
#include <cstdint>
#include <vector>

class Solution {
public:
    auto racecar(int target) -> int {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        constexpr std::uint32_t one_bit = 1U;
        std::vector<int> instructions(static_cast<std::size_t>(target) + 1, 0);
        for (int position = 1; position <= target; ++position) {
            const auto step_bits = static_cast<std::uint32_t>(std::bit_width(static_cast<unsigned>(position)));
            const int steps = static_cast<int>(step_bits);
            const int reach = static_cast<int>((one_bit << step_bits) - one_bit);
            if (reach == position) {
                instructions[static_cast<std::size_t>(position)] = steps;
                continue;
            }

            int best = steps + 1 + instructions[static_cast<std::size_t>(reach - position)];
            const int shorter_reach = (reach - 1) / 2;
            std::uint32_t backwards_bits = 0U;
            for (int backwards = 0; backwards <= steps - 2; ++backwards) {
                const int remaining = position - shorter_reach + static_cast<int>(backwards_bits);
                best = std::min(best, steps + 1 + backwards + instructions[static_cast<std::size_t>(remaining)]);
                backwards_bits = (backwards_bits << 1U) | one_bit;
            }
            instructions[static_cast<std::size_t>(position)] = best;
        }

        return instructions[static_cast<std::size_t>(target)];
    }
};
