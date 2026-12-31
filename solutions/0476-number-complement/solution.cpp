#include <bit>

class Solution {
public:
    auto findComplement(int number) -> int {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        const auto value = static_cast<unsigned int>(number);
        const int bit_length = std::bit_width(value);
        const auto mask = (1U << bit_length) - 1;

        return static_cast<int>((~value) & mask);
    }
};
