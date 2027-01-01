#include <algorithm>
#include <array>
#include <cstddef>
#include <cstdint>
#include <vector>

class Solution {
public:
    auto numDupDigitsAtMostN(int n) -> int {  // NOLINT(readability-convert-member-functions-to-static,readability-identifier-length): LeetCode template requires a non-static member function and fixes the parameter name
        constexpr int kDigitCount = 10;
        constexpr std::int64_t kLeadingDigitChoices = 9;
        std::vector<int> digits;
        for (int value = n; value > 0; value /= kDigitCount) {
            digits.push_back(value % kDigitCount);
        }
        std::ranges::reverse(digits);

        const std::size_t length = digits.size();
        std::int64_t distinct_count = 0;

        for (std::size_t short_length = 1; short_length < length; ++short_length) {
            std::int64_t ways = kLeadingDigitChoices;
            for (std::size_t position = 1; position < short_length; ++position) {
                ways *= static_cast<std::int64_t>(kDigitCount - static_cast<int>(position));
            }
            distinct_count += ways;
        }

        std::array<bool, kDigitCount> used{};
        for (std::size_t position = 0; position < length; ++position) {
            const int current_digit = digits[position];
            const int smallest_allowed = position == 0 ? 1 : 0;

            for (int candidate = smallest_allowed; candidate < current_digit; ++candidate) {
                if (used.at(static_cast<std::size_t>(candidate))) {
                    continue;
                }

                const int free_digits = kDigitCount - static_cast<int>(position) - 1;
                const std::size_t remaining_positions = length - position - 1;
                std::int64_t ways = 1;
                for (std::size_t offset = 0; offset < remaining_positions; ++offset) {
                    ways *= static_cast<std::int64_t>(free_digits - static_cast<int>(offset));
                }
                distinct_count += ways;
            }

            if (used.at(static_cast<std::size_t>(current_digit))) {
                break;
            }
            used.at(static_cast<std::size_t>(current_digit)) = true;

            if (position + 1 == length) {
                ++distinct_count;
            }
        }

        return static_cast<int>(static_cast<std::int64_t>(n) - distinct_count);
    }
};
