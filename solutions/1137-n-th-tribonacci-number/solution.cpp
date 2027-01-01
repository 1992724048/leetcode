class Solution {
public:
    auto tribonacci(int n) -> int {  // NOLINT(readability-convert-member-functions-to-static,readability-identifier-length): LeetCode template requires a non-static member function and fixed parameter name n
        if (n == 0) {
            return 0;
        }
        if (n <= 2) {
            return 1;
        }

        int first = 0;
        int second = 1;
        int third = 1;
        for (int index = 3; index <= n; ++index) {
            const int next = first + second + third;
            first = second;
            second = third;
            third = next;
        }

        return third;
    }
};
