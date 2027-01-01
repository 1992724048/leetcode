#include <algorithm>
#include <vector>

class Solution {
public:
    auto flipAndInvertImage(std::vector<std::vector<int>>& image) -> std::vector<std::vector<int>> {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        for (auto& row : image) {
            std::ranges::reverse(row);
            for (int& cell : row) {
                cell = 1 - cell;
            }
        }

        return image;
    }
};
