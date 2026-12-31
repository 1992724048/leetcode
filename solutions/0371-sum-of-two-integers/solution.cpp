class Solution {
public:
    auto getSum(int a, int b) -> int {  // NOLINT(readability-convert-member-functions-to-static,readability-identifier-length,bugprone-easily-swappable-parameters): LeetCode template fixes the non-static member signature, parameter names and order
        auto left = static_cast<unsigned int>(a);
        auto right = static_cast<unsigned int>(b);
        while (right != 0U) {
            const auto carry = (left & right) << 1U;
            left ^= right;
            right = carry;
        }

        return static_cast<int>(left);
    }
};
