#include <algorithm>
#include <cstddef>
#include <string>
#include <utility>

namespace {

constexpr int decimal_base = 10;

auto add_decimal_strings(const std::string& first, const std::string& second) -> std::string {  // NOLINT(bugprone-easily-swappable-parameters): the addition is commutative, order only mirrors the call site
    std::string reversed_sum;
    reversed_sum.reserve(std::max(first.size(), second.size()) + 1);
    std::size_t first_pos = first.size();
    std::size_t second_pos = second.size();
    int carry = 0;

    while (first_pos > 0 || second_pos > 0 || carry > 0) {
        int digit_sum = carry;
        if (first_pos > 0) {
            --first_pos;
            digit_sum += first[first_pos] - '0';
        }
        if (second_pos > 0) {
            --second_pos;
            digit_sum += second[second_pos] - '0';
        }
        carry = digit_sum / decimal_base;
        reversed_sum.push_back(static_cast<char>('0' + (digit_sum % decimal_base)));
    }

    return {reversed_sum.rbegin(), reversed_sum.rend()};
}

auto has_additive_prefix(const std::string& number, std::size_t first_length, std::size_t second_length) -> bool {  // NOLINT(bugprone-easily-swappable-parameters): the two lengths are validated by the caller in fixed order
    if (first_length > 1 && number[0] == '0') {
        return false;
    }
    if (second_length > 1 && number[first_length] == '0') {
        return false;
    }

    std::string previous = number.substr(0, first_length);
    std::string current = number.substr(first_length, second_length);
    std::size_t position = first_length + second_length;
    if (position >= number.size()) {
        return false;
    }

    while (position < number.size()) {
        std::string next = add_decimal_strings(previous, current);
        if (number.compare(position, next.size(), next) != 0) {
            return false;
        }
        position += next.size();
        previous = std::move(current);
        current = std::move(next);
    }

    return true;
}

}  // namespace

class Solution {
public:
    auto isAdditiveNumber(std::string num) -> bool {  // NOLINT(readability-convert-member-functions-to-static, performance-unnecessary-value-param): LeetCode template fixes the non-static member signature and by-value parameter
        const std::size_t length = num.size();
        for (std::size_t first_length = 1; first_length + 2 <= length; ++first_length) {
            for (std::size_t second_length = 1; first_length + second_length < length; ++second_length) {
                if (has_additive_prefix(num, first_length, second_length)) {
                    return true;
                }
            }
        }
        return false;
    }
};
