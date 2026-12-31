class Solution {
public:
    auto countNumbersWithUniqueDigits(int n) -> int {  // NOLINT(readability-convert-member-functions-to-static,readability-identifier-length): LeetCode template fixes the non-static member signature and parameter name
        constexpr int decimal_base = 10;
        constexpr int first_digit_choices = 9;

        int total = 1;
        int current_length_count = 1;
        for (int length = 1; length <= n; ++length) {
            if (length == 1) {
                current_length_count = first_digit_choices;
            } else {
                current_length_count *= (decimal_base - length + 1);
            }

            total += current_length_count;
        }

        return total;
    }
};
