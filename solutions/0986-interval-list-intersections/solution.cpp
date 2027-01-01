#include <algorithm>
#include <cstddef>
#include <vector>

class Solution {
public:
    auto intervalIntersection(std::vector<std::vector<int>>& firstList, std::vector<std::vector<int>>& secondList) -> std::vector<std::vector<int>> {  // NOLINT(readability-convert-member-functions-to-static,bugprone-easily-swappable-parameters): LeetCode template requires a non-static member function and fixes the parameter order
        std::vector<std::vector<int>> intersections;
        std::size_t first_index = 0;
        std::size_t second_index = 0;

        while (first_index < firstList.size() && second_index < secondList.size()) {
            const int start = std::max(firstList[first_index][0], secondList[second_index][0]);
            const int end = std::min(firstList[first_index][1], secondList[second_index][1]);
            if (start <= end) {
                intersections.push_back({start, end});
            }

            if (firstList[first_index][1] < secondList[second_index][1]) {
                ++first_index;
            } else {
                ++second_index;
            }
        }

        return intersections;
    }
};
