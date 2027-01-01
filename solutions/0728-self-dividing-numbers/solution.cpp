#include <vector>

class Solution {
public:
    auto selfDividingNumbers(int left, int right) -> std::vector<int> {  // NOLINT(readability-convert-member-functions-to-static,bugprone-easily-swappable-parameters): LeetCode template requires a non-static member function and fixes the (left, right) parameter order
        std::vector<int> dividing_numbers;
        for (int candidate = left; candidate <= right; ++candidate) {
            if (is_self_dividing(candidate)) {
                dividing_numbers.push_back(candidate);
            }
        }

        return dividing_numbers;
    }

private:
    static auto is_self_dividing(int number) -> bool {
        constexpr int decimal_base = 10;
        for (int remaining = number; remaining > 0; remaining /= decimal_base) {
            const int digit = remaining % decimal_base;
            if (digit == 0 || number % digit != 0) {
                return false;
            }
        }

        return true;
    }
};
