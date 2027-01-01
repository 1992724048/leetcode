#include <array>
#include <cstdint>
#include <string>

namespace {

constexpr std::int64_t kMaxSeed = 99999;
constexpr std::int64_t kRootLimit = 1'000'000'000;
constexpr std::int64_t kDecimalBase = 10;

auto is_palindrome(const std::int64_t value) -> bool {
    std::int64_t remaining = value;
    std::int64_t reversed = 0;
    while (remaining > 0) {
        reversed = (reversed * kDecimalBase) + (remaining % kDecimalBase);
        remaining /= kDecimalBase;
    }

    return reversed == value;
}

auto build_palindrome(const std::int64_t seed, const bool odd_length) -> std::int64_t {
    std::int64_t result = seed;
    std::int64_t remaining = odd_length ? (seed / kDecimalBase) : seed;
    while (remaining > 0) {
        result = (result * kDecimalBase) + (remaining % kDecimalBase);
        remaining /= kDecimalBase;
    }

    return result;
}

}  // namespace

class Solution {
public:
    auto superpalindromesInRange(std::string left, std::string right) -> int {  // NOLINT(readability-convert-member-functions-to-static,performance-unnecessary-value-param,bugprone-easily-swappable-parameters): LeetCode template requires a non-static member function with these by-value parameters
        const std::int64_t low = std::stoll(left);
        const std::int64_t high = std::stoll(right);
        int total = 0;

        for (std::int64_t seed = 1; seed <= kMaxSeed; ++seed) {
            const std::array<std::int64_t, 2> roots{
                build_palindrome(seed, true),
                build_palindrome(seed, false),
            };
            for (const std::int64_t root : roots) {
                if (root >= kRootLimit) {
                    continue;
                }
                const std::int64_t square = root * root;
                if (square >= low && square <= high && is_palindrome(square)) {
                    ++total;
                }
            }
        }

        return total;
    }
};
