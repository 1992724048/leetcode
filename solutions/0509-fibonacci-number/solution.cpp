class Solution {
public:
    auto fib(int index) -> int {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        int previous = 0;
        int current = 1;

        for (int step = 0; step < index; ++step) {
            const int next = previous + current;
            previous = current;
            current = next;
        }

        return previous;
    }
};
