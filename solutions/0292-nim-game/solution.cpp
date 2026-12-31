class Solution {
public:
    auto canWinNim(int n) -> bool {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        constexpr int losing_multiple = 4;
        return n % losing_multiple != 0;
    }
};
