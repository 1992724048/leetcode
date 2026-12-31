class Solution {
public:
    auto minSteps(int n) -> int {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        int steps = 0;
        int remaining = n;
        for (int factor = 2; factor * factor <= remaining; ++factor) {
            while (remaining % factor == 0) {
                steps += factor;
                remaining /= factor;
            }
        }

        if (remaining > 1) {
            steps += remaining;
        }

        return steps;
    }
};
