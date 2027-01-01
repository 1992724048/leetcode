#include <cstdint>
#include <cstdlib>

class Solution {
public:
    auto reachNumber(int target) -> int {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        const std::int64_t distance = std::abs(static_cast<std::int64_t>(target));
        std::int64_t moves = 0;
        std::int64_t position = 0;
        while (position < distance || (position - distance) % 2 != 0) {
            ++moves;
            position += moves;
        }
        return static_cast<int>(moves);
    }
};
