#include <algorithm>
#include <cstddef>
#include <utility>
#include <vector>

class Solution {
public:
    auto maxChunksToSorted(std::vector<int>& arr) -> int {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        int chunks = 0;
        int prefix_max = -1;
        for (std::size_t index = 0; index < arr.size(); ++index) {
            prefix_max = std::max(prefix_max, arr[index]);
            if (std::cmp_equal(prefix_max, index)) {
                ++chunks;
            }
        }
        return chunks;
    }
};
