#include <cstdint>
#include <string>

namespace {

constexpr std::int64_t min_base = 2;
constexpr int min_digits = 3;
constexpr int max_digits = 60;

auto compare_repunit(std::int64_t n, std::int64_t base, int digits) -> int {  // NOLINT(bugprone-easily-swappable-parameters): n and base are distinct operands always passed in fixed order
    std::int64_t sum = 0;
    std::int64_t term = 1;

    for (int position = 0; position < digits; ++position) {
        sum += term;
        if (sum > n) {
            return 1;
        }

        if (position + 1 < digits) {
            if (term > n / base) {
                return 1;
            }
            term *= base;
        }
    }

    return (sum == n) ? 0 : -1;
}

auto find_base(std::int64_t n, int digits) -> std::int64_t {
    std::int64_t low = min_base;
    std::int64_t high = n - 1;

    while (low <= high) {
        const std::int64_t mid = low + ((high - low) / 2);
        const int verdict = compare_repunit(n, mid, digits);
        if (verdict == 0) {
            return mid;
        }
        if (verdict < 0) {
            low = mid + 1;
        } else {
            high = mid - 1;
        }
    }

    return 0;
}

}  // namespace

class Solution {
public:
    auto smallestGoodBase(std::string n) -> std::string {  // NOLINT(readability-convert-member-functions-to-static,readability-identifier-length,performance-unnecessary-value-param): LeetCode template fixes the non-static member signature and parameter names
        const auto value = std::stoll(n);

        for (int digits = max_digits; digits >= min_digits; --digits) {
            const std::int64_t base = find_base(value, digits);
            if (base != 0) {
                return std::to_string(base);
            }
        }

        return std::to_string(value - 1);
    }
};
