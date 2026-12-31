#include <cstdint>

namespace {

constexpr std::int64_t digit_base = 10;
constexpr int answer_modulus = 1337;

auto make_palindrome(std::int64_t half) -> std::int64_t {
    std::int64_t value = half;
    for (std::int64_t rest = half; rest > 0; rest /= digit_base) {
        value = (value * digit_base) + (rest % digit_base);
    }

    return value;
}

}  // namespace

class Solution {
public:
    auto largestPalindrome(int n) -> int {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        constexpr int single_digit_limit = 1;
        constexpr int single_digit_answer = 9;

        if (n <= single_digit_limit) {
            return single_digit_answer;
        }

        std::int64_t max_half = 1;
        for (int i = 0; i < n; ++i) {
            max_half *= digit_base;
        }
        const std::int64_t min_half = max_half / digit_base;
        --max_half;

        for (std::int64_t half = max_half; half >= min_half; --half) {
            const std::int64_t palindrome = make_palindrome(half);
            for (std::int64_t factor = max_half; factor * factor >= palindrome; --factor) {
                if (palindrome % factor == 0) {
                    return static_cast<int>(palindrome % answer_modulus);
                }
            }
        }

        return 0;
    }
};
