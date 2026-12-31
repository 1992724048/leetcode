#include <bit>

class Solution {
public:
    auto hammingWeight(int number) -> int {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        return std::popcount(static_cast<unsigned int>(number));
    }
};
