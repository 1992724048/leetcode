class Solution {
public:
    auto addDigits(int num) -> int {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template fixes the non-static member signature
        if (num == 0) {
            return 0;
        }

        constexpr int digital_root_modulus = 9;
        return 1 + ((num - 1) % digital_root_modulus);
    }
};
