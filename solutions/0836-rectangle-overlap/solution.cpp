#include <algorithm>
#include <vector>

class Solution {
public:
    auto isRectangleOverlap(std::vector<int>& rec1, std::vector<int>& rec2) -> bool {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        const bool overlap_x = std::max(rec1[0], rec2[0]) < std::min(rec1[2], rec2[2]);
        const bool overlap_y = std::max(rec1[1], rec2[1]) < std::min(rec1[3], rec2[3]);

        return overlap_x && overlap_y;
    }
};
