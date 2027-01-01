class Solution {
public:
    auto smallestRepunitDivByK(int k) -> int {  // NOLINT(readability-convert-member-functions-to-static,readability-identifier-length): LeetCode template requires a non-static member function and fixes the parameter name
        constexpr int kEvenDivisor = 2;
        constexpr int kFiveFactor = 5;
        constexpr int kDecimalBase = 10;
        if (k % kEvenDivisor == 0 || k % kFiveFactor == 0) {
            return -1;
        }

        int remainder = 0;
        for (int length = 1; length <= k; ++length) {
            remainder = ((remainder * kDecimalBase) + 1) % k;
            if (remainder == 0) {
                return length;
            }
        }

        return -1;
    }
};
