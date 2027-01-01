#include <algorithm>
#include <array>
#include <cstddef>
#include <cstdint>

namespace {

constexpr int kImpossibleCost = 1'000'000'000;
constexpr int kZeroPositionWeight = 2;
constexpr std::size_t kMinBase = 2;
constexpr std::size_t kMaxBase = 100;
constexpr unsigned kDivisionShift = 36;

// For base in [2, 100] and dividends up to 2e8, magic = ceil(2^36 / base) makes
// floor(dividend * magic / 2^36) equal floor(dividend / base): the error term stays below 1 / base
// (2e8 / 2^36 < 0.003 <= 1 / 100) and the 64-bit product stays below 2e8 * 2^35 < 2^64.
constexpr auto make_division_magic() -> std::array<std::uint64_t, kMaxBase + 1> {
    std::array<std::uint64_t, kMaxBase + 1> table{};
    auto* const entries = table.data();
    for (std::size_t base = kMinBase; base <= kMaxBase; ++base) {
        entries[base] = ((std::uint64_t{1} << kDivisionShift) + base - 1) / base;
    }
    return table;
}

constexpr auto kDivisionMagic = make_division_magic();

auto division_magic_for(int base) -> std::uint64_t {
    const auto* const entries = kDivisionMagic.data();
    return entries[static_cast<std::size_t>(base)];
}

auto place_weight(int position) -> int {
    return position == 0 ? kZeroPositionWeight : position;
}

class ExpressionCostSolver {
public:
    explicit ExpressionCostSolver(int base) : base_(base), division_magic_(division_magic_for(base)) {}

    [[nodiscard]] auto minimum_operator_count(int target) const -> int {
        int exact_cost = 0;
        int carry_cost = kImpossibleCost;
        int position = 0;
        int remaining = target;
        while (remaining > 0) {
            const auto quotient = static_cast<int>(
                (static_cast<std::uint64_t>(remaining) * division_magic_) >> kDivisionShift);
            const int digit = remaining - (quotient * base_);
            const int weight = place_weight(position);
            const int carry_digit = digit + 1;

            int next_exact = kImpossibleCost;
            int next_carry = kImpossibleCost;
            if (digit == 0) {
                next_exact = exact_cost;
            } else {
                next_exact = exact_cost + (digit * weight);
                next_carry = exact_cost + ((base_ - digit) * weight);
            }
            if (carry_digit == base_) {
                next_carry = std::min(next_carry, carry_cost);
            } else {
                next_exact = std::min(next_exact, carry_cost + (carry_digit * weight));
                next_carry = std::min(next_carry, carry_cost + ((base_ - carry_digit) * weight));
            }

            exact_cost = next_exact;
            carry_cost = next_carry;
            remaining = quotient;
            ++position;
        }

        return std::min(exact_cost, carry_cost + place_weight(position));
    }

private:
    int base_;
    std::uint64_t division_magic_;
};

}  // namespace

class Solution {
public:
    auto leastOpsExpressTarget(int x, int target) -> int {  // NOLINT(readability-convert-member-functions-to-static,readability-identifier-length,bugprone-easily-swappable-parameters): LeetCode template fixes the non-static member signature and parameter names/order
        ExpressionCostSolver solver(x);
        return solver.minimum_operator_count(target) - 1;
    }
};
