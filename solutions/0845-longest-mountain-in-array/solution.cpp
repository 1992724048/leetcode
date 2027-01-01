#include <algorithm>
#include <cstddef>
#include <vector>

class Solution {
public:
    auto longestMountain(std::vector<int>& arr) -> int {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        int upward = 0;
        int downward = 0;
        int best = 0;

        for (std::size_t index = 1; index < arr.size(); ++index) {
            if (arr[index] > arr[index - 1]) {
                if (downward > 0) {
                    upward = 0;
                    downward = 0;
                }
                ++upward;
            } else if (arr[index] < arr[index - 1]) {
                if (upward > 0 || downward > 0) {
                    ++downward;
                }
            } else {
                upward = 0;
                downward = 0;
            }

            if (upward > 0 && downward > 0) {
                best = std::max(best, upward + downward + 1);
            }
        }

        return best;
    }
};
