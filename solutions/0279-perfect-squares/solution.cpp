#include <algorithm>
#include <cstddef>
#include <limits>
#include <vector>

class Solution {
public:
    auto numSquares(int n) -> int {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        std::vector<int> least_count(static_cast<std::size_t>(n) + 1, std::numeric_limits<int>::max());
        least_count[0] = 0;

        for (int value = 1; value <= n; ++value) {
            for (int root = 1; root * root <= value; ++root) {
                const int square = root * root;
                least_count[static_cast<std::size_t>(value)] = std::min(
                    least_count[static_cast<std::size_t>(value)],
                    least_count[static_cast<std::size_t>(value - square)] + 1);
            }
        }

        return least_count[static_cast<std::size_t>(n)];
    }
};
