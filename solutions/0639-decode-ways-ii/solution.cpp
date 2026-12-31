#include <cstddef>
#include <string>
#include <vector>

namespace {
constexpr int decimal_base = 10;
constexpr int two_digit_min = decimal_base;
constexpr int two_digit_max = 26;
constexpr int wildcard_digit_count = 9;
constexpr int wildcard_second_with_one = 9;
constexpr int wildcard_second_with_two = 6;
constexpr int wildcard_pair_count = wildcard_second_with_one + wildcard_second_with_two;

auto count_two_digit_ways(char first, char second) -> int {
    if (first == '*' && second == '*') {
        return wildcard_pair_count;
    }
    if (first == '*') {
        return second <= '6' ? 2 : 1;
    }
    if (second == '*') {
        if (first == '1') {
            return wildcard_second_with_one;
        }
        if (first == '2') {
            return wildcard_second_with_two;
        }
        return 0;
    }

    const int value = ((first - '0') * decimal_base) + (second - '0');
    return value >= two_digit_min && value <= two_digit_max ? 1 : 0;
}
}  // namespace

class Solution {
public:
    auto numDecodings(std::string s) -> int {  // NOLINT(readability-convert-member-functions-to-static, readability-identifier-length): LeetCode template requires a non-static member function with this parameter name
        constexpr long long modulus = 1000000007;
        const std::size_t length = s.size();
        std::vector<long long> ways(length + 1, 0);
        ways[0] = 1;

        for (std::size_t i = 1; i <= length; ++i) {
            const char current = s[i - 1];
            long long total = 0;
            if (current == '*') {
                total += ways[i - 1] * wildcard_digit_count;
            } else if (current != '0') {
                total += ways[i - 1];
            }

            if (i >= 2) {
                total += ways[i - 2] * count_two_digit_ways(s[i - 2], current);
            }

            ways[i] = total % modulus;
        }

        return static_cast<int>(ways[length]);
    }
};
