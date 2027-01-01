#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <vector>

class Solution {
public:
    auto maximumSum(std::vector<int>& arr) -> int {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        constexpr std::int64_t negative_infinity = std::numeric_limits<std::int64_t>::min() / 2;

        std::int64_t best_without_deletion = arr[0];
        std::int64_t best_with_deletion = negative_infinity;
        std::int64_t answer = arr[0];

        for (std::size_t index = 1; index < arr.size(); ++index) {
            const std::int64_t value = arr[index];
            const std::int64_t next_without = std::max(best_without_deletion + value, value);
            const std::int64_t next_with = std::max(best_with_deletion + value, best_without_deletion);
            best_without_deletion = next_without;
            best_with_deletion = next_with;
            answer = std::max({answer, best_without_deletion, best_with_deletion});
        }

        return static_cast<int>(answer);
    }
};
