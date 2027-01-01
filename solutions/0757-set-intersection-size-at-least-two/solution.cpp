#include <algorithm>
#include <vector>

class Solution {
public:
    auto intersectionSizeTwo(std::vector<std::vector<int>>& intervals) -> int {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        std::sort(intervals.begin(), intervals.end(), [](const std::vector<int>& left, const std::vector<int>& right) -> bool {
            if (left[1] != right[1]) {
                return left[1] < right[1];
            }
            return left[0] > right[0];
        });

        int chosen = 0;
        int second_largest = -1;
        int largest = -1;
        for (const std::vector<int>& interval : intervals) {
            const int start = interval[0];
            const int end = interval[1];
            if (start <= second_largest) {
                continue;
            }
            if (start <= largest) {
                ++chosen;
                if (end > largest) {
                    second_largest = largest;
                    largest = end;
                } else {
                    second_largest = end - 1;
                }
                continue;
            }
            chosen += 2;
            second_largest = end - 1;
            largest = end;
        }
        return chosen;
    }
};
