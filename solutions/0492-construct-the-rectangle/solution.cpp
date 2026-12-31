#include <cmath>
#include <vector>

class Solution {
public:
    auto constructRectangle(int area) -> std::vector<int> {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        int width = static_cast<int>(std::sqrt(static_cast<double>(area)));
        while (area % width != 0) {
            --width;
        }

        return {area / width, width};
    }
};
