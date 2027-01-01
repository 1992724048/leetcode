#include <vector>

class Solution {
public:
    auto lemonadeChange(std::vector<int>& bills) -> bool {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        constexpr int kFiveDollarBill = 5;
        constexpr int kTenDollarBill = 10;
        int five_count = 0;
        int ten_count = 0;
        for (const int bill : bills) {
            if (bill == kFiveDollarBill) {
                ++five_count;
            } else if (bill == kTenDollarBill) {
                if (five_count == 0) {
                    return false;
                }
                --five_count;
                ++ten_count;
            } else {
                if (ten_count > 0 && five_count > 0) {
                    --ten_count;
                    --five_count;
                } else if (five_count >= 3) {
                    five_count -= 3;
                } else {
                    return false;
                }
            }
        }

        return true;
    }
};
