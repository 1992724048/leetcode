#include <cstdint>

class Solution {
public:
    auto brokenCalc(int startValue, int target) -> int {  // NOLINT(readability-convert-member-functions-to-static,bugprone-easily-swappable-parameters): LeetCode template requires a non-static member function and fixes the parameter order
        constexpr std::int64_t even_divisor = 2;

        std::int64_t current = target;
        const auto start = static_cast<std::int64_t>(startValue);
        int operations = 0;

        while (current > start) {
            if (current % even_divisor == 0) {
                current /= even_divisor;
            } else {
                ++current;
            }
            ++operations;
        }

        return operations + static_cast<int>(start - current);
    }
};
