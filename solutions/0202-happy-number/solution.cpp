namespace {

constexpr int decimal_base = 10;

auto squared_digit_sum(int value) -> int {
    int sum = 0;

    while (value > 0) {
        const int digit = value % decimal_base;
        sum += digit * digit;
        value /= decimal_base;
    }

    return sum;
}

}  // namespace

class Solution {
public:
    auto isHappy(int number) -> bool {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        int slow = number;
        int fast = squared_digit_sum(number);

        while (fast != 1 && slow != fast) {
            slow = squared_digit_sum(slow);
            fast = squared_digit_sum(squared_digit_sum(fast));
        }

        return fast == 1;
    }
};
