class Solution {
public:
    auto hasAlternatingBits(int n) -> bool {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        const auto value = static_cast<unsigned int>(n);
        const unsigned int alternating = value ^ (value >> 1);
        return (alternating & (alternating + 1)) == 0;
    }
};
