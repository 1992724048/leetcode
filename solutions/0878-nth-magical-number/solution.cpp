#include <algorithm>
#include <numeric>

namespace {

constexpr long long kModulus = 1000000007;

}  // namespace

class Solution {
public:
    auto nthMagicalNumber(int n, int a, int b) -> int {  // NOLINT(readability-convert-member-functions-to-static, readability-identifier-length, bugprone-easily-swappable-parameters): LeetCode template fixes the non-static member signature and parameter names
        const long long first = a;
        const long long second = b;
        const long long common = std::lcm(first, second);
        const long long needed = n;

        long long low = 1;
        long long high = std::min(first, second) * needed;
        while (low < high) {
            const long long middle = low + ((high - low) / 2);
            const long long count = (middle / first) + (middle / second) - (middle / common);
            if (count >= needed) {
                high = middle;
            } else {
                low = middle + 1;
            }
        }

        return static_cast<int>(low % kModulus);
    }
};
