class Solution {
public:
    auto trailingZeroes(int n) -> int {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        constexpr int factor = 5;
        int zero_count = 0;
        int current = n;

        while (current > 0) {
            current /= factor;
            zero_count += current;
        }

        return zero_count;
    }
};
