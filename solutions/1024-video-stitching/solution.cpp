#include <algorithm>
#include <cstddef>
#include <vector>

class Solution {
public:
    auto videoStitching(std::vector<std::vector<int>>& clips, int time) -> int {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        std::ranges::sort(clips);

        int used = 0;
        int covered = 0;
        std::size_t index = 0;
        while (covered < time) {
            int farthest = covered;
            while (index < clips.size() && clips[index][0] <= covered) {
                farthest = std::max(farthest, clips[index][1]);
                ++index;
            }

            if (farthest == covered) {
                return -1;
            }

            covered = farthest;
            ++used;
        }

        return used;
    }
};
