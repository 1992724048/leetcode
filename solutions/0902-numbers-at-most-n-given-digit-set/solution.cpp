#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <string>
#include <vector>

class Solution {
public:
    auto atMostNGivenDigitSet(std::vector<std::string>& digits, int n) -> int {  // NOLINT(readability-convert-member-functions-to-static,readability-identifier-length): LeetCode template requires a non-static member function and fixes the parameter name
        const std::string bound = std::to_string(n);
        std::vector<int> digit_values;
        digit_values.reserve(digits.size());
        for (const std::string& item : digits) {
            digit_values.push_back(item.front() - '0');
        }

        const auto choices = static_cast<std::int64_t>(digit_values.size());
        std::vector<std::int64_t> powers(bound.size() + 1, 1);
        for (std::size_t index = 1; index < powers.size(); ++index) {
            powers[index] = powers[index - 1] * choices;
        }

        std::int64_t total = 0;
        for (std::size_t length = 1; length < bound.size(); ++length) {
            total += powers[length];
        }

        for (std::size_t index = 0; index < bound.size(); ++index) {
            const int current = bound[index] - '0';
            const auto smaller = std::ranges::count_if(digit_values, [current](int value) -> bool {
                return value < current;
            });
            total += static_cast<std::int64_t>(smaller) * powers[bound.size() - 1 - index];
            if (std::ranges::find(digit_values, current) == digit_values.end()) {
                return static_cast<int>(total);
            }
        }

        return static_cast<int>(total + 1);
    }
};
