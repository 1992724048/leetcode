#include <algorithm>
#include <cstddef>
#include <vector>

class Solution {
public:
    auto maxDistToClosest(std::vector<int>& seats) -> int {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        const int len = static_cast<int>(seats.size());
        int best = 0;
        int previous = -1;

        for (int index = 0; index < len; ++index) {
            if (seats[index] != 1) {
                continue;
            }

            if (previous == -1) {
                best = std::max(best, index);
            } else {
                best = std::max(best, (index - previous) / 2);
            }
            previous = index;
        }

        best = std::max(best, len - 1 - previous);
        return best;
    }
};
