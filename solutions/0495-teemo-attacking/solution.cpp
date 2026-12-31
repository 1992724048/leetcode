#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <vector>

class Solution {
public:
    auto findPoisonedDuration(std::vector<int>& timeSeries, int duration) -> int {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        if (timeSeries.empty()) {
            return 0;
        }

        std::int64_t total = duration;
        for (std::size_t index = 1; index < timeSeries.size(); ++index) {
            const std::int64_t gap = static_cast<std::int64_t>(timeSeries.at(index))
                - static_cast<std::int64_t>(timeSeries.at(index - 1));
            total += std::min<std::int64_t>(static_cast<std::int64_t>(duration), gap);
        }

        return static_cast<int>(total);
    }
};
