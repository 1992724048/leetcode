#include <algorithm>
#include <cstddef>
#include <vector>

class Solution {
public:
    auto pathInZigZagTree(int label) -> std::vector<int> {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        int depth = 0;
        for (int value = label; value > 0; value /= 2) {
            ++depth;
        }

        int level_start = 1;
        for (int step = 1; step < depth; ++step) {
            level_start *= 2;
        }
        int level_end = (level_start * 2) - 1;
        int logical = (depth % 2 == 0) ? (level_start + level_end - label) : label;

        std::vector<int> path;
        path.reserve(static_cast<std::size_t>(depth));
        while (depth >= 1) {
            const int actual = (depth % 2 == 0) ? (level_start + level_end - logical) : logical;
            path.push_back(actual);
            logical /= 2;
            level_start /= 2;
            level_end = (level_start * 2) - 1;
            --depth;
        }

        std::ranges::reverse(path);
        return path;
    }
};
