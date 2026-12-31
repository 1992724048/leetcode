#include <cstdint>

class Solution {
public:
    auto isPerfectSquare(int num) -> bool {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        const auto target = static_cast<std::int64_t>(num);
        std::int64_t low = 1;
        std::int64_t high = target;
        while (low <= high) {
            const std::int64_t middle = low + ((high - low) / 2);
            const std::int64_t square = middle * middle;
            if (square == target) {
                return true;
            }

            if (square < target) {
                low = middle + 1;
            } else {
                high = middle - 1;
            }
        }

        return false;
    }
};
