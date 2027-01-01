#include <algorithm>
#include <string>

class Solution {
public:
    auto baseNeg2(int n) -> std::string {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        if (n == 0) {
            return "0";
        }

        std::string digits;
        int remaining = n;
        while (remaining != 0) {
            const int bit = static_cast<int>(static_cast<unsigned int>(remaining) & 1U);
            digits.push_back(static_cast<char>('0' + bit));
            remaining = (remaining - bit) / -2;
        }

        std::ranges::reverse(digits);
        return digits;
    }
};
