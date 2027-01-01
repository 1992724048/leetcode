#include <cstddef>
#include <limits>
#include <string>
#include <vector>

namespace {

constexpr int kMaxValue = std::numeric_limits<int>::max();
constexpr long long kDecimalBase = 10;

auto parse_chunk(const std::string& digits, std::size_t start, std::size_t length, int& value) -> bool {
    if (length > 1 && digits[start] == '0') {
        return false;
    }

    long long parsed = 0;
    for (std::size_t offset = 0; offset < length; ++offset) {
        parsed = (parsed * kDecimalBase) + (digits[start + offset] - '0');
        if (parsed > kMaxValue) {
            return false;
        }
    }

    value = static_cast<int>(parsed);
    return true;
}

auto continue_sequence(const std::string& digits, std::size_t position, int previous, int current, std::vector<int>& sequence) -> bool {  // NOLINT(bugprone-easily-swappable-parameters): arguments follow the natural reading order of the sequence state
    if (position == digits.size()) {
        return true;
    }

    const long long target = static_cast<long long>(previous) + static_cast<long long>(current);
    if (target > kMaxValue) {
        return false;
    }

    const std::string expected = std::to_string(target);
    if (position + expected.size() > digits.size() || digits.compare(position, expected.size(), expected) != 0) {
        return false;
    }

    const int next_value = static_cast<int>(target);
    sequence.push_back(next_value);
    if (continue_sequence(digits, position + expected.size(), current, next_value, sequence)) {
        return true;
    }
    sequence.pop_back();

    return false;
}

}  // namespace

class Solution {
public:
    auto splitIntoFibonacci(std::string num) -> std::vector<int> {  // NOLINT(readability-convert-member-functions-to-static, performance-unnecessary-value-param): LeetCode template requires a non-static member function with a by-value parameter
        const std::size_t len = num.size();
        std::vector<int> sequence;

        for (std::size_t first_len = 1; first_len + 1 < len; ++first_len) {
            int first = 0;
            if (!parse_chunk(num, 0, first_len, first)) {
                break;
            }

            for (std::size_t second_len = 1; first_len + second_len < len; ++second_len) {
                int second = 0;
                if (!parse_chunk(num, first_len, second_len, second)) {
                    break;
                }

                sequence.clear();
                sequence.push_back(first);
                sequence.push_back(second);
                if (continue_sequence(num, first_len + second_len, first, second, sequence)) {
                    return sequence;
                }
            }
        }

        return std::vector<int>{};
    }
};
