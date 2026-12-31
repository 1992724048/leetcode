class Solution {
public:
    auto isPalindrome(int number) -> bool {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        constexpr int decimal_base = 10;

        if (number < 0 || (number % decimal_base == 0 && number != 0)) {
            return false;
        }

        int reversed_half = 0;
        while (number > reversed_half) {
            const int digit = number % decimal_base;
            number /= decimal_base;
            reversed_half = (reversed_half * decimal_base) + digit;
        }

        return number == reversed_half || number == reversed_half / decimal_base;
    }
};
