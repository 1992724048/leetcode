#include <bit>

namespace {

constexpr auto is_prime(const int value) -> bool {
    if (value < 2) {
        return false;
    }
    for (int divisor = 2; divisor * divisor <= value; ++divisor) {
        if (value % divisor == 0) {
            return false;
        }
    }
    return true;
}

}  // namespace

class Solution {
public:
    auto countPrimeSetBits(int left, int right) -> int {  // NOLINT(readability-convert-member-functions-to-static,bugprone-easily-swappable-parameters): LeetCode template requires a non-static member function with these parameters
        int total = 0;
        for (int value = left; value <= right; ++value) {
            if (is_prime(std::popcount(static_cast<unsigned int>(value)))) {
                ++total;
            }
        }
        return total;
    }
};
