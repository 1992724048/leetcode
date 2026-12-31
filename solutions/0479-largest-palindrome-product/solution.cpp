#include <cmath>
#include <cstdint>

namespace {

constexpr std::int64_t digit_base = 10;
constexpr int answer_modulus = 1337;
constexpr std::uint64_t pair_terms = 2;
constexpr std::uint64_t squared_scale = 4;

auto make_palindrome(const std::int64_t half) -> std::int64_t {
    std::int64_t value = half;
    for (std::int64_t rest = half; rest > 0; rest /= digit_base) {
        value = (value * digit_base) + (rest % digit_base);
    }

    return value;
}

auto integer_sqrt(const std::uint64_t value) -> std::uint64_t {
    auto root = static_cast<std::uint64_t>(std::sqrt(static_cast<double>(value)));
    while ((root + 1) * (root + 1) <= value) {
        ++root;
    }
    while (root * root > value) {
        --root;
    }

    return root;
}

auto has_digit_factor_pair(const std::uint64_t palindrome, const std::uint64_t min_factor, const std::uint64_t max_factor) -> bool {
    if (palindrome > max_factor * max_factor) {
        return false;
    }

    const std::uint64_t quadrupled = palindrome * squared_scale;
    const std::uint64_t floor_double_root = integer_sqrt(quadrupled);
    const std::uint64_t min_sum = (floor_double_root * floor_double_root == quadrupled) ? floor_double_root : floor_double_root + 1;
    const std::uint64_t max_sum = max_factor + (palindrome / max_factor);

    for (std::uint64_t sum = min_sum; sum <= max_sum; ++sum) {
        const std::uint64_t discriminant = (sum * sum) - quadrupled;
        const std::uint64_t difference = integer_sqrt(discriminant);
        if (difference * difference != discriminant) {
            continue;
        }

        if (((sum - difference) % pair_terms) != 0) {
            continue;
        }

        const std::uint64_t lower_factor = (sum - difference) / pair_terms;
        const std::uint64_t upper_factor = (sum + difference) / pair_terms;
        if (lower_factor >= min_factor && upper_factor <= max_factor && lower_factor * upper_factor == palindrome) {
            return true;
        }
    }

    return false;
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

        std::int64_t max_factor = 1;
        for (int i = 0; i < n; ++i) {
            max_factor *= digit_base;
        }
        const std::int64_t min_factor = max_factor / digit_base;
        --max_factor;

        const auto factor_bound = static_cast<std::uint64_t>(max_factor);
        const auto lower_bound = static_cast<std::uint64_t>(min_factor);
        for (std::int64_t half = max_factor; half >= min_factor; --half) {
            const std::int64_t palindrome = make_palindrome(half);
            if (has_digit_factor_pair(static_cast<std::uint64_t>(palindrome), lower_bound, factor_bound)) {
                return static_cast<int>(palindrome % answer_modulus);
            }
        }

        return 0;
    }
};
