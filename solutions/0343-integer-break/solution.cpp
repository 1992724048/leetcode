class Solution {
public:
    auto integerBreak(int n) -> int {  // NOLINT(readability-convert-member-functions-to-static, readability-identifier-length): LeetCode template fixes the non-static member signature and parameter name
        if (n <= 3) {
            return n - 1;
        }

        int product = 1;
        int remaining = n;
        while (remaining > 4) {
            product *= 3;
            remaining -= 3;
        }

        return product * remaining;
    }
};
