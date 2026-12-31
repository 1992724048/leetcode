#include <vector>

namespace {

constexpr int pow_modulus = 1337;
constexpr int decimal_base = 10;

auto mod_pow(const int value, int power) -> int {
    int result = 1;
    int current = value % pow_modulus;
    while (power > 0) {
        if (power % 2 == 1) {
            result = result * current % pow_modulus;
        }

        current = current * current % pow_modulus;
        power /= 2;
    }

    return result;
}

}  // namespace

class Solution {
public:
    auto superPow(int a, std::vector<int>& b) -> int {  // NOLINT(readability-convert-member-functions-to-static,readability-identifier-length): LeetCode template fixes the non-static member signature and parameter names
        const int reduced_base = a % pow_modulus;
        int result = 1;
        for (const int digit : b) {
            result = mod_pow(result, decimal_base) * mod_pow(reduced_base, digit) % pow_modulus;
        }

        return result;
    }
};
