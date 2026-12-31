#include <cmath>

namespace {

constexpr int kReductionFactor = 4;
constexpr int kLegendreModulus = 8;
constexpr int kLegendreForbiddenRemainder = 7;

auto is_perfect_square(const int value) -> bool {
    const int root = static_cast<int>(std::sqrt(static_cast<double>(value)));
    return root * root == value;
}

}  // namespace

class Solution {
public:
    auto numSquares(int n) -> int {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        if (n <= 0) {
            return 0;
        }

        if (is_perfect_square(n)) {
            return 1;
        }

        int reduced = n;
        while (reduced % kReductionFactor == 0) {
            reduced /= kReductionFactor;
        }

        if (reduced % kLegendreModulus == kLegendreForbiddenRemainder) {
            return 4;
        }

        for (int first = 1; first * first <= n; ++first) {
            if (is_perfect_square(n - (first * first))) {
                return 2;
            }
        }

        return 3;
    }
};
