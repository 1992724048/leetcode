#include <array>
#include <cstddef>

namespace {

constexpr int decimal_base = 10;
constexpr int max_power_exponent = 30;
constexpr std::size_t digit_kinds = 10;

auto digit_counts(int value) -> std::array<int, digit_kinds> {
    std::array<int, digit_kinds> counts{};
    while (value > 0) {
        ++counts[static_cast<std::size_t>(value % decimal_base)];  // NOLINT(cppcoreguidelines-pro-bounds-constant-array-index): digit remainder is always within the digit count table
        value /= decimal_base;
    }

    return counts;
}

}  // namespace

class Solution {
public:
    auto reorderedPowerOf2(int n) -> bool {  // NOLINT(readability-convert-member-functions-to-static, readability-identifier-length): LeetCode template fixes the non-static member signature and parameter name
        const auto target = digit_counts(n);

        for (int exponent = 0; exponent <= max_power_exponent; ++exponent) {
            const auto power = static_cast<int>(1U << static_cast<unsigned int>(exponent));
            if (digit_counts(power) == target) {
                return true;
            }
        }

        return false;
    }
};
