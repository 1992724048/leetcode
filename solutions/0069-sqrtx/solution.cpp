#include <cstdint>

class Solution {
public:
    auto mySqrt(int value) -> int {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        const std::int64_t target = value;

        std::int64_t low = 0;
        std::int64_t high = target;
        std::int64_t floor_root = 0;

        while (low <= high) {
            const std::int64_t middle = low + ((high - low) / 2);
            const std::int64_t square = middle * middle;

            if (square <= target) {
                floor_root = middle;
                low = middle + 1;
            } else {
                high = middle - 1;
            }
        }

        return static_cast<int>(floor_root);
    }
};
