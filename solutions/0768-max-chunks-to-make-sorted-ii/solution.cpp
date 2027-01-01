#include <algorithm>
#include <cstddef>
#include <limits>
#include <vector>

class Solution {
public:
    auto maxChunksToSorted(std::vector<int>& arr) -> int {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        const std::size_t length = arr.size();
        std::vector<int> suffix_min(length + 1, std::numeric_limits<int>::max());
        for (std::size_t index = length; index > 0; --index) {
            suffix_min[index - 1] = std::min(suffix_min[index], arr[index - 1]);
        }

        int chunks = 0;
        int prefix_max = std::numeric_limits<int>::min();
        for (std::size_t index = 0; index < length; ++index) {
            prefix_max = std::max(prefix_max, arr[index]);
            if (prefix_max <= suffix_min[index + 1]) {
                ++chunks;
            }
        }
        return chunks;
    }
};
