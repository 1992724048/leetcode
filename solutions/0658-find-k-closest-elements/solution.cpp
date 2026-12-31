#include <cstddef>
#include <vector>

class Solution {
public:
    auto findClosestElements(std::vector<int>& arr, int k, int x) -> std::vector<int> {  // NOLINT(bugprone-easily-swappable-parameters, readability-convert-member-functions-to-static, readability-identifier-length): LeetCode template fixes the parameter order, parameter names and non-static member function
        const auto width = static_cast<std::size_t>(k);
        std::size_t low = 0;
        std::size_t high = arr.size() - width;
        while (low < high) {
            const auto middle = low + ((high - low) / 2);
            if (x - arr[middle] > arr[middle + width] - x) {
                low = middle + 1;
            } else {
                high = middle;
            }
        }

        return {arr.begin() + static_cast<std::ptrdiff_t>(low), arr.begin() + static_cast<std::ptrdiff_t>(low + width)};
    }
};
