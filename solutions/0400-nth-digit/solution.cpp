#include <cstddef>
#include <string>

namespace {

constexpr long long digit_size_base = 10;
constexpr long long first_count_per_digit = 9;

}  // namespace

class Solution {
public:
    auto findNthDigit(int n) -> int {  // NOLINT(readability-convert-member-functions-to-static,readability-identifier-length): LeetCode template requires a non-static member function with parameter named n
        long long remaining = n;
        long long length = 1;
        long long count = first_count_per_digit;
        long long start = 1;

        while (remaining > length * count) {
            remaining -= length * count;
            ++length;
            count *= digit_size_base;
            start *= digit_size_base;
        }

        const long long number = start + ((remaining - 1) / length);
        const std::string text = std::to_string(number);
        const auto digit_index = static_cast<std::size_t>((remaining - 1) % length);
        return text.at(digit_index) - '0';
    }
};
