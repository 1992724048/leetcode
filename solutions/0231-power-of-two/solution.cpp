class Solution {
public:
    auto isPowerOfTwo(int n) -> bool {  // NOLINT(readability-convert-member-functions-to-static, readability-identifier-length): LeetCode template fixes the non-static member signature and parameter name
        return n > 0 && (n & (n - 1)) == 0;
    }
};
