#include <cstddef>
#include <vector>

namespace {

constexpr int arrangement_modulus = 1'000'000'007;

auto factorial_mod(int count) -> long long {
    long long result = 1;
    for (int factor = 2; factor <= count; ++factor) {
        result = result * factor % arrangement_modulus;
    }
    return result;
}

}  // namespace

class Solution {
public:
    auto numPrimeArrangements(int n) -> int {  // NOLINT(readability-convert-member-functions-to-static,readability-identifier-length): LeetCode template fixes the non-static member signature and parameter name
        std::vector<bool> composite(static_cast<std::size_t>(n) + 1, false);
        int prime_count = 0;
        for (int value = 2; value <= n; ++value) {
            if (composite[static_cast<std::size_t>(value)]) {
                continue;
            }
            ++prime_count;
            for (int multiple = value * value; multiple <= n; multiple += value) {
                composite[static_cast<std::size_t>(multiple)] = true;
            }
        }

        const int composite_count = n - prime_count;
        return static_cast<int>(factorial_mod(prime_count) * factorial_mod(composite_count) % arrangement_modulus);
    }
};
