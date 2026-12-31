#include <cstddef>
#include <vector>

class Solution {
public:
    auto countBits(int n) -> std::vector<int> {  // NOLINT(readability-convert-member-functions-to-static, readability-identifier-length): LeetCode template fixes the non-static member signature and parameter name
        std::vector<int> counts(static_cast<std::size_t>(n) + 1, 0);
        for (int value = 1; value <= n; ++value) {
            const auto index = static_cast<std::size_t>(value);
            counts[index] = counts[index >> 1] + (value & 1);
        }

        return counts;
    }
};
