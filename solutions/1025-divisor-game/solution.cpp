class Solution {
public:
    auto divisorGame(int n) -> bool {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        // 偶数方总能减 1 把奇数交给对手，奇数方只能把偶数交给对手，故先手胜当且仅当 n 为偶数。
        return n % 2 == 0;
    }
};
