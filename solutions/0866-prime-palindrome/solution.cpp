#include <array>
#include <cstddef>
#include <vector>

namespace {

constexpr int decimal_base = 10;
constexpr int max_palindrome_digits = 9;
constexpr int square_root_limit = 15000;

auto primes_up_to_limit() -> std::vector<int> {
    std::vector<bool> composite(square_root_limit, false);
    std::vector<int> primes;

    for (int candidate = 2; candidate < square_root_limit; ++candidate) {
        if (composite[static_cast<std::size_t>(candidate)]) {
            continue;
        }

        primes.push_back(candidate);
        for (long long multiple = 1LL * candidate * candidate; multiple < square_root_limit; multiple += candidate) {
            composite[static_cast<std::size_t>(multiple)] = true;
        }
    }

    return primes;
}

auto is_prime(int value) -> bool {
    if (value < 2) {
        return false;
    }

    static const std::vector<int> primes = primes_up_to_limit();
    for (const int prime : primes) {
        if (1LL * prime * prime > value) {
            break;
        }
        if (value % prime == 0) {
            return value == prime;
        }
    }

    return true;
}

auto make_odd_palindrome(int prefix) -> int {
    long long palindrome = prefix;
    int rest = prefix / decimal_base;

    while (rest > 0) {
        palindrome = (palindrome * decimal_base) + (rest % decimal_base);
        rest /= decimal_base;
    }

    return static_cast<int>(palindrome);
}

}  // namespace

class Solution {
public:
    auto primePalindrome(int n) -> int {  // NOLINT(readability-convert-member-functions-to-static, readability-identifier-length): LeetCode template fixes the non-static member signature and parameter name
        constexpr std::array<int, 5> kSmallPrimePalindromes{2, 3, 5, 7, 11};
        for (const int single : kSmallPrimePalindromes) {
            if (n <= single) {
                return single;
            }
        }

        int digits = 0;
        for (int value = n; value > 0; value /= decimal_base) {
            ++digits;
        }

        // Every even-length palindrome is divisible by 11, so only odd lengths need testing beyond 11.
        for (int length = (digits % 2 == 0) ? digits + 1 : digits; length <= max_palindrome_digits; length += 2) {
            const int half = (length + 1) / 2;
            int lowest_prefix = 1;
            for (int position = 1; position < half; ++position) {
                lowest_prefix *= decimal_base;
            }

            const int highest_prefix = lowest_prefix * decimal_base;
            for (int prefix = lowest_prefix; prefix < highest_prefix; ++prefix) {
                const int candidate = make_odd_palindrome(prefix);
                if (candidate < n) {
                    continue;
                }
                if (is_prime(candidate)) {
                    return candidate;
                }
            }
        }

        return -1;
    }
};
