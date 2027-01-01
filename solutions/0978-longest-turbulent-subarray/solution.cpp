#include <algorithm>
#include <cstddef>
#include <vector>

class Solution {
public:
    auto maxTurbulenceSize(std::vector<int>& arr) -> int {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        int best = 1;
        int increasing = 1;
        int decreasing = 1;

        for (std::size_t i = 1; i < arr.size(); ++i) {
            if (arr[i] > arr[i - 1]) {
                increasing = decreasing + 1;
                decreasing = 1;
            } else if (arr[i] < arr[i - 1]) {
                decreasing = increasing + 1;
                increasing = 1;
            } else {
                increasing = 1;
                decreasing = 1;
            }

            best = std::max(best, increasing);
            best = std::max(best, decreasing);
        }

        return best;
    }
};
