#include <bit>

class Solution {
public:
    auto hammingDistance(int first_number, int second_number) -> int {  // NOLINT(readability-convert-member-functions-to-static,bugprone-easily-swappable-parameters): LeetCode template requires a non-static member function with the (x, y) parameter order
        return std::popcount(static_cast<unsigned int>(first_number ^ second_number));
    }
};
