// The rand7() API is already defined for you.
// int rand7();
// @return a random integer in the range 1 to 7

namespace {

constexpr int rand7_upper = 7;
constexpr int rand10_upper = 10;
constexpr int accepted_upper = 40;

}  // namespace

class Solution {
public:
    auto rand10() -> int {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        while (true) {
            const int value = ((rand7() - 1) * rand7_upper) + rand7();
            if (value <= accepted_upper) {
                return ((value - 1) % rand10_upper) + 1;
            }
        }
    }
};
