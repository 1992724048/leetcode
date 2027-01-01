#include <cstddef>
#include <vector>

class Solution {
public:
    auto peakIndexInMountainArray(std::vector<int>& arr) -> int {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        std::size_t low = 0;
        std::size_t high = arr.size() - 1;
        while (low < high) {
            const std::size_t middle = low + ((high - low) / 2);
            if (arr[middle] < arr[middle + 1]) {
                low = middle + 1;
            } else {
                high = middle;
            }
        }

        return static_cast<int>(low);
    }
};
