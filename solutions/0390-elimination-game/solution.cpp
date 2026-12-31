class Solution {
public:
    auto lastRemaining(int n) -> int {  // NOLINT(readability-convert-member-functions-to-static,readability-identifier-length): LeetCode template requires a non-static member function with parameter named n
        int head = 1;
        int remaining = n;
        int step = 1;
        bool left_to_right = true;

        while (remaining > 1) {
            if (left_to_right || remaining % 2 == 1) {
                head += step;
            }

            remaining /= 2;
            step *= 2;
            left_to_right = !left_to_right;
        }

        return head;
    }
};
