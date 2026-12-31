#include <string>

class Solution {
public:
    auto numDecodings(std::string digits) -> int {  // NOLINT(readability-convert-member-functions-to-static,performance-unnecessary-value-param): LeetCode template requires a non-static member function with a by-value parameter
        if (digits.empty()) {
            return 0;
        }

        const int length = static_cast<int>(digits.size());
        int older_ways = 1;
        int previous_ways = digits[0] != '0' ? 1 : 0;

        for (int i = 2; i <= length; ++i) {
            const char current = digits[i - 1];
            const char previous = digits[i - 2];
            const bool pair_with_one = previous == '1';
            const bool pair_with_two = previous == '2' && current <= '6';
            int current_ways = 0;

            if (current != '0') {
                current_ways += previous_ways;
            }
            if (pair_with_one || pair_with_two) {
                current_ways += older_ways;
            }

            older_ways = previous_ways;
            previous_ways = current_ways;
        }

        return previous_ways;
    }
};
