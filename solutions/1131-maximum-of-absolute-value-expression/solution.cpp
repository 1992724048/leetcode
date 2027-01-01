#include <algorithm>
#include <array>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <vector>

class Solution {
public:
    auto maxAbsValExpr(std::vector<int>& arr1, std::vector<int>& arr2) -> int {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        const std::array<std::array<int, 2>, 4> sign_pairs{{{1, 1}, {1, -1}, {-1, 1}, {-1, -1}}};
        std::int64_t best = 0;

        for (const std::array<int, 2>& sign_pair : sign_pairs) {
            std::int64_t lowest = std::numeric_limits<std::int64_t>::max();
            std::int64_t highest = std::numeric_limits<std::int64_t>::min();
            for (std::size_t index = 0; index < arr1.size(); ++index) {
                const std::int64_t first_term = static_cast<std::int64_t>(sign_pair[0]) * arr1[index];
                const std::int64_t second_term = static_cast<std::int64_t>(sign_pair[1]) * arr2[index];
                const std::int64_t value = (first_term + second_term) + static_cast<std::int64_t>(index);
                lowest = std::min(lowest, value);
                highest = std::max(highest, value);
            }
            best = std::max(best, highest - lowest);
        }

        return static_cast<int>(best);
    }
};
