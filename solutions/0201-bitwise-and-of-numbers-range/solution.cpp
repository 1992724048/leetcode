class Solution {
public:
    auto rangeBitwiseAnd(int left, int right) -> int {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        int shifted_bits = 0;
        while (left < right) {
            left >>= 1;
            right >>= 1;
            ++shifted_bits;
        }

        return left << shifted_bits;
    }
};
