#include <array>
#include <cstddef>

namespace {

constexpr int highest_bit = 30;
constexpr std::size_t ways_count = highest_bit + 2;

auto build_ways() -> std::array<int, ways_count> {
    std::array<int, ways_count> ways{};
    ways.at(0) = 1;
    ways.at(1) = 2;
    for (std::size_t i = 2; i < ways_count; ++i) {
        ways.at(i) = ways.at(i - 1) + ways.at(i - 2);
    }

    return ways;
}

}  // namespace

class Solution {
public:
    auto findIntegers(int n) -> int {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        const std::array<int, ways_count> ways = build_ways();
        int result = 0;
        int previous_bit = 0;

        for (int bit = highest_bit; bit >= 0; --bit) {
            if (((n >> bit) & 1) == 0) {
                previous_bit = 0;
                continue;
            }

            result += ways.at(static_cast<std::size_t>(bit));
            if (previous_bit == 1) {
                return result;
            }

            previous_bit = 1;
        }

        return result + 1;
    }
};
